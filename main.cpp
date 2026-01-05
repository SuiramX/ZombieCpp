#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <algorithm>

using namespace std;

// ==============================
// STRUCTURES
// ==============================
struct Population
{
    int humains;
    int zombies;
    int infectes;
};

// ==============================
// PROBABILITÉS (%)
// ==============================
const int PROBA_RENCONTRE = 20;
const int PROBA_INFECTION = 40;
const int PROBA_MORT_HUMAIN = 10;
const int PROBA_MORT_ZOMBIE = 10;
const int PROBA_ZOMBIFICATION = 25;
const int PROBA_MORT_INFECTE = 30;
const int PROBA_GUERISON = 10;

// ==============================
// SIMULATION RENCONTRES
// ==============================
Population simulerRencontresZombies(Population pop)
{
    for (int i = 0; i < pop.zombies; ++i)
    {
        if (rand() % 100 < PROBA_RENCONTRE && pop.humains > 0)
        {
            int resultat = rand() % 100;

            if (resultat < PROBA_INFECTION)
            {
                pop.humains--;
                pop.infectes++;
            }
            else if (resultat < PROBA_INFECTION + PROBA_MORT_HUMAIN)
            {
                pop.humains--;
            }
            else if (resultat < PROBA_INFECTION + PROBA_MORT_HUMAIN + PROBA_MORT_ZOMBIE)
            {
                pop.zombies--;
            }
        }
    }
    return pop;
}

// ==============================
// ÉVOLUTION DES INFECTÉS
// ==============================
Population simulerEvolutionInfectes(Population pop)
{
    int nouveauxZombies = 0;
    int morts = 0;
    int gueris = 0;

    for (int i = 0; i < pop.infectes; ++i)
    {
        int resultat = rand() % 100;

        if (resultat < PROBA_ZOMBIFICATION)
            nouveauxZombies++;
        else if (resultat < PROBA_ZOMBIFICATION + PROBA_MORT_INFECTE)
            morts++;
        else if (resultat < PROBA_ZOMBIFICATION + PROBA_MORT_INFECTE + PROBA_GUERISON)
            gueris++;
    }

    int infectesGueris = min(2 * gueris, pop.infectes);

    pop.infectes -= (nouveauxZombies + morts + infectesGueris);
    pop.zombies += nouveauxZombies;
    pop.humains += infectesGueris;

    return pop;
}

// ==============================
// CONDITIONS DE VICTOIRE
// ==============================
bool victoireZombies(const Population &pop)
{
    return pop.humains == 0 && pop.infectes == 0;
}

bool victoireHumains(const Population &pop)
{
    return pop.zombies == 0 && pop.infectes == 0;
}

// ==============================
// EXPORT CSV
// ==============================
void exporterDonnees(const vector<Population> &historique)
{
    ofstream fichier("apocalypse_zombie_heure_par_heure.csv");
    fichier << "Heure,Humains,Zombies,Infectes\n";

    for (size_t i = 0; i < historique.size(); ++i)
    {
        fichier << i << ","
                << historique[i].humains << ","
                << historique[i].zombies << ","
                << historique[i].infectes << "\n";
    }
    fichier.close();
}

// ==============================
// MAIN
// ==============================
int main()
{
    srand(time(nullptr));

    Population pop = {10000, 100, 0};
    vector<Population> historique;
    historique.push_back(pop);

    string gagnant = "Aucun";
    int heureVictoire = -1;

    const int MAX_HEURES = 5000;

    for (int heure = 1; heure <= MAX_HEURES; ++heure)
    {
        pop = simulerRencontresZombies(pop);
        pop = simulerEvolutionInfectes(pop);

        historique.push_back(pop);

        if (victoireZombies(pop))
        {
            gagnant = "Zombies";
            heureVictoire = heure;
            break;
        }

        if (victoireHumains(pop))
        {
            gagnant = "Humains";
            heureVictoire = heure;
            break;
        }
    }

    exporterDonnees(historique);

    // ==============================
    // RÉSULTAT PRÉDICTIF
    // ==============================
    cout << "===== PRÉDICTION APOCALYPSE ZOMBIE =====\n";
    cout << "Gagnant : " << gagnant << endl;

    if (heureVictoire != -1)
    {
        cout << "Temps de victoire : "
             << heureVictoire << " heures ("
             << heureVictoire / 24 << " jours)\n";
    }
    else
    {
        cout << "Aucun gagnant atteint après "
             << MAX_HEURES << " heures\n";
    }

    cout << "Données exportées : apocalypse_zombie_heure_par_heure.csv\n";

    return 0;
}
