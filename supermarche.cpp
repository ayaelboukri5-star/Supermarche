#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

// ---------- Données du supermarché ----------
const int NB_PRODUITS = 5;
const string NOMS[NB_PRODUITS] = {"Riz 1kg", "Huile 1L", "Sucre 1kg", "The 250g", "Lait 1L"};
const double PRIX[NB_PRODUITS] = {15.00, 28.00, 9.50, 25.00, 8.50};

const double SEUIL_REMISE_VOLUME = 200.0;  // à adapter selon l'énoncé
const double TAUX_REMISE_VOLUME  = 0.10;
const double TAUX_REMISE_FIDELITE = 0.05;
const double TAUX_TVA = 0.20;

// ---------- Fonctions utilitaires ----------
void afficherMenu() {
    cout << "\n--- MENU PRODUITS ---\n";
    for (int i = 0; i < NB_PRODUITS; i++)
        cout << i + 1 << ". " << left << setw(12) << NOMS[i]
             << fixed << setprecision(2) << PRIX[i] << " DH\n";
    cout << "0. Terminer la saisie\n";
}

int lireEntier(const string& message, int min, int max) {
    int x;
    while (true) {
        cout << message;
        if (cin >> x && x >= min && x <= max) return x;
        cout << "Saisie invalide, recommencez.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    string client;
    cout << "Nom du client : ";
    getline(cin, client);

    double sousTotal = 0.0;
    int nbArticles = 0;

    // ---------- Saisie des articles ----------
    int choix;
    do {
        afficherMenu();
        choix = lireEntier("Votre choix : ", 0, NB_PRODUITS);
        if (choix != 0) {
            int qte = lireEntier("Quantite : ", 1, 1000);
            sousTotal += PRIX[choix - 1] * qte;
            nbArticles += qte;
        }
    } while (choix != 0);

    if (nbArticles == 0) {
        cout << "Aucun article saisi.\n";
        return 0;
    }

    // ---------- Carte de fidélité ----------
    char carte;
    do {
        cout << "Carte de fidelite (o/n) ? ";
        cin >> carte;
        carte = tolower(carte);
    } while (carte != 'o' && carte != 'n');

    // ---------- Calculs ----------
    double remiseVolume = 0.0, remiseFidelite = 0.0;

    if (sousTotal >= SEUIL_REMISE_VOLUME)
        remiseVolume = sousTotal * TAUX_REMISE_VOLUME;

    double apresVolume = sousTotal - remiseVolume;

    if (carte == 'o')
        remiseFidelite = apresVolume * TAUX_REMISE_FIDELITE;

    double netHT = apresVolume - remiseFidelite;
    double tva = netHT * TAUX_TVA;
    double totalTTC = netHT + tva;

    // ---------- Paiement ----------
    double verse;
    do {
        cout << "Montant verse par le client (DH) : ";
        while (!(cin >> verse)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Saisie invalide. Montant verse (DH) : ";
        }
        if (verse < totalTTC)
            cout << "Montant insuffisant !\n";
    } while (verse < totalTTC);

    double monnaie = verse - totalTTC;

    // ---------- Ticket ----------
    cout << fixed << setprecision(2);
    cout << "\n=========== TICKET DE CAISSE ===========\n";
    cout << left << setw(18) << "Client"          << ": " << client << "\n";
    cout << setw(18) << "Nombre d'articles"       << ": " << nbArticles << "\n";
    cout << setw(18) << "Sous-total brut"         << ": " << sousTotal << " DH\n";
    cout << setw(18) << "Remise volume"           << ": -" << remiseVolume << " DH ("
         << (int)(TAUX_REMISE_VOLUME * 100) << "%)\n";
    cout << setw(18) << "Remise fidelite"         << ": -" << remiseFidelite << " DH ("
         << (carte == 'o' ? (int)(TAUX_REMISE_FIDELITE * 100) : 0) << "%)\n";
    cout << setw(18) << "Net hors taxe"           << ": " << netHT << " DH\n";
    cout << setw(18) << "TVA (20%)"               << ": +" << tva << " DH\n";
    cout << setw(18) << "TOTAL A PAYER"           << ": " << totalTTC << " DH\n";
    cout << "========================================\n";
    cout << setw(18) << "Montant verse (DH)"      << ": " << verse << "\n";
    cout << setw(18) << "Monnaie a rendre"        << ": " << monnaie << " DH\n";
    cout << "Merci pour votre visite !\n";

    return 0;
}