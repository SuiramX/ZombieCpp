import pandas as pd
import matplotlib.pyplot as plt


def main():
    data = pd.read_csv("apocalypse_zombie_heure_par_heure.csv")

    # Détection du vainqueur
    victoire_zombies = data[
        (data["Humains"] == 0) & (data["Infectes"] == 0)
    ]

    victoire_humains = data[
        (data["Zombies"] == 0) & (data["Infectes"] == 0)
    ]

    if not victoire_zombies.empty:
        gagnant = "Zombies"
        heure_victoire = victoire_zombies.iloc[0]["Heure"]
    elif not victoire_humains.empty:
        gagnant = "Humains"
        heure_victoire = victoire_humains.iloc[0]["Heure"]
    else:
        gagnant = "Aucun"
        heure_victoire = None

    # ==============================
    # Affichage console
    # ==============================
    print("===== PRÉDICTION =====")
    print(f"Gagnant : {gagnant}")

    if heure_victoire is not None:
        print(f"Temps de victoire : {heure_victoire} heures "
              f"({heure_victoire // 24} jours)")
    else:
        print("Aucune victoire atteinte")

    # ==============================
    # Visualisation
    # ==============================
    plt.figure(figsize=(14, 6))
    plt.plot(data["Heure"], data["Humains"], label="Humains")
    plt.plot(data["Heure"], data["Infectes"], label="Infectés")
    plt.plot(data["Heure"], data["Zombies"], label="Zombies")

    if heure_victoire is not None:
        plt.axvline(
            x=heure_victoire,
            linestyle="--",
            label=f"Victoire des {gagnant}"
        )

    plt.title("Prédiction de l'issue de l'apocalypse zombie")
    plt.xlabel("Heure")
    plt.ylabel("Population")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()
