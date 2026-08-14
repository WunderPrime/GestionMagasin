// ======================= CONFIGURATION =======================
const API = "http://localhost:8080/api";

// État du panier en cours (côté client uniquement, tant que pas encaissé)
let panier = []; // [{produitId, nom, prixUnitaire, quantite, stockDisponible}]
let produitsCache = [];
let clientsCache = [];

// ======================= UTILITAIRES =======================

function dh(montant) {
  return Number(montant).toLocaleString('fr-FR', { minimumFractionDigits: 2, maximumFractionDigits: 2 }) + " DH";
}

async function appelApi(chemin, options = {}) {
  const reponse = await fetch(API + chemin, {
    headers: { "Content-Type": "application/json" },
    ...options
  });
  const corps = await reponse.json().catch(() => ({}));
  if (!reponse.ok) {
    throw new Error(corps.erreur || `Erreur ${reponse.status}`);
  }
  return corps;
}

// ======================= NAVIGATION =======================

document.querySelectorAll('.nav-item').forEach(btn => {
  btn.addEventListener('click', () => {
    document.querySelectorAll('.nav-item').forEach(b => b.classList.remove('active'));
    btn.classList.add('active');
    document.querySelectorAll('.vue').forEach(v => v.classList.add('vue-cachee'));
    document.getElementById('vue-' + btn.dataset.vue).classList.remove('vue-cachee');

    if (btn.dataset.vue === 'stats') chargerStats();
  });
});

// ======================= VERIFICATION CONNEXION =======================

async function verifierConnexion() {
  const point = document.getElementById('statutConnexion');
  const texte = document.getElementById('statutTexte');
  try {
    await appelApi('/stats');
    point.className = 'status-dot ok';
    texte.textContent = 'API connectée';
  } catch (e) {
    point.className = 'status-dot erreur';
    texte.textContent = 'API injoignable (port 8080)';
  }
}

// ======================= PRODUITS =======================

async function chargerProduits(motCle = '') {
  const chemin = motCle ? `/produits?nom=${encodeURIComponent(motCle)}` : '/produits';
  produitsCache = await appelApi(chemin);
  afficherTableProduits(produitsCache);
  if (!motCle) afficherProduitsCaisse(produitsCache);
}

function afficherTableProduits(produits) {
  const corps = document.querySelector('#tableProduits tbody');
  if (produits.length === 0) {
    corps.innerHTML = `<tr><td colspan="7" class="vide-message">Aucun produit.</td></tr>`;
    return;
  }
  corps.innerHTML = produits.map(p => `
    <tr>
      <td class="num">${p.id}</td>
      <td>${p.nom}${p.stockFaible ? '<span class="badge-faible">Stock faible</span>' : ''}</td>
      <td>${p.categorie}</td>
      <td class="num">${dh(p.prix)}</td>
      <td class="num">${p.quantite}</td>
      <td class="num">${p.seuilAlerte}</td>
      <td><button class="bouton-icone" onclick="supprimerProduit(${p.id})" title="Supprimer">✕</button></td>
    </tr>
  `).join('');
}

async function supprimerProduit(id) {
  if (!confirm("Supprimer ce produit ?")) return;
  await appelApi(`/produits/${id}`, { method: 'DELETE' });
  await chargerProduits();
}

document.getElementById('formProduit').addEventListener('submit', async (e) => {
  e.preventDefault();
  const donnees = Object.fromEntries(new FormData(e.target));
  await appelApi('/produits', {
    method: 'POST',
    body: JSON.stringify({
      nom: donnees.nom,
      categorie: donnees.categorie,
      prix: parseFloat(donnees.prix),
      quantite: parseInt(donnees.quantite, 10),
      seuilAlerte: parseInt(donnees.seuilAlerte || 5, 10)
    })
  });
  e.target.reset();
  await chargerProduits();
});

document.getElementById('rechercheProduits').addEventListener('input', (e) => {
  chargerProduits(e.target.value);
});

// ======================= CLIENTS =======================

async function chargerClients() {
  clientsCache = await appelApi('/clients');
  afficherTableClients(clientsCache);
  afficherSelectClients(clientsCache);
}

function afficherTableClients(clients) {
  const corps = document.querySelector('#tableClients tbody');
  if (clients.length === 0) {
    corps.innerHTML = `<tr><td colspan="5" class="vide-message">Aucun client.</td></tr>`;
    return;
  }
  corps.innerHTML = clients.map(c => `
    <tr>
      <td class="num">${c.id}</td>
      <td>${c.nom}</td>
      <td class="num">${c.telephone || '—'}</td>
      <td>${c.email || '—'}</td>
      <td class="num">${c.pointsFidelite} pts</td>
      <td><button class="bouton-icone" onclick="supprimerClient(${c.id})" title="Supprimer">✕</button></td>
    </tr>
  `).join('');
}

function afficherSelectClients(clients) {
  const select = document.getElementById('selectClient');
  const valeurActuelle = select.value;
  select.innerHTML = `<option value="-1">— Vente sans client —</option>` +
    clients.map(c => `<option value="${c.id}">${c.nom}</option>`).join('');
  select.value = valeurActuelle || "-1";
}

async function supprimerClient(id) {
  if (!confirm("Supprimer ce client ?")) return;
  await appelApi(`/clients/${id}`, { method: 'DELETE' });
  await chargerClients();
}

document.getElementById('formClient').addEventListener('submit', async (e) => {
  e.preventDefault();
  const donnees = Object.fromEntries(new FormData(e.target));
  await appelApi('/clients', { method: 'POST', body: JSON.stringify(donnees) });
  e.target.reset();
  await chargerClients();
});

// ======================= CAISSE (PANIER + VENTE) =======================

function afficherProduitsCaisse(produits) {
  const corps = document.querySelector('#tableProduitsCaisse tbody');
  if (produits.length === 0) {
    corps.innerHTML = `<tr><td colspan="4" class="vide-message">Aucun produit.</td></tr>`;
    return;
  }
  corps.innerHTML = produits.map(p => {
    const dejaAjoute = panier.find(l => l.produitId === p.id);
    const disponible = p.quantite - (dejaAjoute ? dejaAjoute.quantite : 0);
    return `
      <tr>
        <td>${p.nom}</td>
        <td class="num">${dh(p.prix)}</td>
        <td class="num">${disponible}</td>
        <td><button class="bouton-ajout" ${disponible <= 0 ? 'disabled' : ''}
              onclick="ajouterAuPanier(${p.id})">+ Ajouter</button></td>
      </tr>
    `;
  }).join('');
}

document.getElementById('rechercheCaisse').addEventListener('input', async (e) => {
  const chemin = e.target.value ? `/produits?nom=${encodeURIComponent(e.target.value)}` : '/produits';
  const resultat = await appelApi(chemin);
  afficherProduitsCaisse(resultat);
});

function ajouterAuPanier(produitId) {
  const p = produitsCache.find(pr => pr.id === produitId);
  if (!p) return;
  const existant = panier.find(l => l.produitId === produitId);
  if (existant) {
    if (existant.quantite < p.quantite) existant.quantite += 1;
  } else {
    panier.push({ produitId: p.id, nom: p.nom, prixUnitaire: p.prix, quantite: 1 });
  }
  rafraichirTicket();
  afficherProduitsCaisse(produitsCache);
}

function retirerDuPanier(produitId) {
  panier = panier.filter(l => l.produitId !== produitId);
  rafraichirTicket();
  afficherProduitsCaisse(produitsCache);
}

function rafraichirTicket() {
  const zone = document.getElementById('ticketLignes');
  const boutonEncaisser = document.getElementById('btnEncaisser');

  if (panier.length === 0) {
    zone.innerHTML = `<p class="ticket-vide">Aucun article pour l'instant.</p>`;
    boutonEncaisser.disabled = true;
  } else {
    zone.innerHTML = panier.map(l => `
      <div class="ticket-ligne">
        <div>
          <div class="nom">${l.nom}</div>
          <div class="details">${l.quantite} × ${dh(l.prixUnitaire)}</div>
        </div>
        <div style="display:flex; align-items:center; gap:10px;">
          <span class="sous-total">${dh(l.quantite * l.prixUnitaire)}</span>
          <button class="bouton-icone" onclick="retirerDuPanier(${l.produitId})" title="Retirer">✕</button>
        </div>
      </div>
    `).join('');
    boutonEncaisser.disabled = false;
  }

  const total = panier.reduce((s, l) => s + l.quantite * l.prixUnitaire, 0);
  document.getElementById('ticketTotal').textContent = dh(total);
}

document.getElementById('btnEncaisser').addEventListener('click', async () => {
  const messageEl = document.getElementById('ticketMessage');
  const clientId = parseInt(document.getElementById('selectClient').value, 10);
  messageEl.textContent = '';
  messageEl.className = 'ticket-message';

  try {
    await appelApi('/ventes', {
      method: 'POST',
      body: JSON.stringify({
        clientId,
        panier: panier.map(l => ({ produitId: l.produitId, quantite: l.quantite }))
      })
    });
    messageEl.textContent = "Vente enregistrée !";
    messageEl.className = 'ticket-message succes';
    panier = [];
    rafraichirTicket();
    await chargerProduits();
    await chargerClients();
    await chargerHistorique();
  } catch (e) {
    messageEl.textContent = e.message;
    messageEl.className = 'ticket-message erreur';
  }
});

async function chargerHistorique() {
  const ventes = await appelApi('/ventes');
  const corps = document.querySelector('#tableHistorique tbody');
  if (ventes.length === 0) {
    corps.innerHTML = `<tr><td colspan="5" class="vide-message">Aucune vente enregistrée.</td></tr>`;
    return;
  }
  const parId = Object.fromEntries(clientsCache.map(c => [c.id, c.nom]));
  corps.innerHTML = ventes.slice().reverse().map(v => `
    <tr>
      <td class="num">#${v.id}</td>
      <td class="num">${v.date}</td>
      <td>${v.clientId !== -1 ? (parId[v.clientId] || '—') : '—'}</td>
      <td>${v.lignes.map(l => `${l.nomProduit} ×${l.quantite}`).join(', ')}</td>
      <td class="num">${dh(v.total)}</td>
    </tr>
  `).join('');
}

// ======================= STATISTIQUES =======================

async function chargerStats() {
  const stats = await appelApi('/stats');
  document.getElementById('statCA').textContent = dh(stats.chiffreAffaires);
  document.getElementById('statStock').textContent = dh(stats.valeurStock);
  document.getElementById('statVentes').textContent = stats.nbVentes;
  document.getElementById('statClients').textContent = stats.nbClients;

  const topZone = document.getElementById('topProduits');
  if (stats.topProduits.length === 0) {
    topZone.innerHTML = `<p class="vide-message">Pas encore de ventes.</p>`;
  } else {
    const max = Math.max(...stats.topProduits.map(p => p.quantite));
    topZone.innerHTML = stats.topProduits.map((p, i) => `
      <div class="top-ligne">
        <span class="rang">${i + 1}</span>
        <span style="width:120px;">${p.nom}</span>
        <div class="barre-fond"><div class="barre" style="width:${(p.quantite / max) * 100}%"></div></div>
        <span class="valeur">${p.quantite} vendu(s)</span>
      </div>
    `).join('');
  }

  const faibleZone = document.getElementById('stockFaibleListe');
  if (stats.stockFaible.length === 0) {
    faibleZone.innerHTML = `<p class="vide-message">Tous les stocks sont au vert.</p>`;
  } else {
    faibleZone.innerHTML = stats.stockFaible.map(p => `
      <div class="top-ligne">
        <span style="flex:1;">${p.nom}</span>
        <span class="valeur">${p.quantite} / seuil ${p.seuilAlerte}</span>
      </div>
    `).join('');
  }
}

// ======================= INITIALISATION =======================

async function initialiser() {
  await verifierConnexion();
  await Promise.all([chargerProduits(), chargerClients()]);
  await chargerHistorique();
  rafraichirTicket();
}

initialiser();
