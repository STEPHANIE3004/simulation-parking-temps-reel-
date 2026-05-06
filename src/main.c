#include "../include/parking.h"

/* ═══════════════════════════════════════════════════════════════════════
 *  Simulation temps réel d'un parking intelligent
 *  Auteure : Vanelle Stéphanie MANGOUA DJOUSSEU
 * ═══════════════════════════════════════════════════════════════════════ */

/* Simule un délai de stationnement (en secondes réelles pour la démo) */
static void simuler_stationnement(int secondes) {
#ifdef _WIN32
    /* Windows : Sleep en millisecondes */
    extern void Sleep(unsigned long ms);
    Sleep(secondes * 1000);
#else
    #include <unistd.h>
    sleep(secondes);
#endif
}

int main(void) {
    Parking parc;
    parking_init(&parc);

    printf("\n╔══════════════════════════════════════╗\n");
    printf("║  SIMULATION PARKING TEMPS RÉEL       ║\n");
    printf("║  Capacité : %d places / %d niveaux   ║\n", NB_PLACES, NB_NIVEAUX);
    printf("╚══════════════════════════════════════╝\n\n");

    /* ── Scénario 1 : entrées successives ── */
    printf("=== Scénario 1 : Entrées ===\n");
    parking_entree(&parc, "AB-123-CD");
    parking_entree(&parc, "EF-456-GH");
    parking_entree(&parc, "IJ-789-KL");
    parking_entree(&parc, "MN-012-OP");
    parking_entree(&parc, "QR-345-ST");

    parking_afficher_etat(&parc);

    /* ── Scénario 2 : réservation ── */
    printf("=== Scénario 2 : Réservation de la place 10 ===\n");
    parking_reserver(&parc, 10);
    parking_afficher_etat(&parc);

    /* ── Scénario 3 : tentative de double entrée ── */
    printf("=== Scénario 3 : Double entrée (doit être refusée) ===\n");
    parking_entree(&parc, "AB-123-CD");

    /* ── Scénario 4 : sorties avec tickets ── */
    printf("=== Scénario 4 : Sorties ===\n");
    /* Petite pause pour avoir une durée non nulle */
    simuler_stationnement(2);

    parking_sortie(&parc, "EF-456-GH");
    parking_sortie(&parc, "IJ-789-KL");

    /* ── Scénario 5 : véhicule non présent ── */
    printf("=== Scénario 5 : Sortie d'un véhicule absent ===\n");
    parking_sortie(&parc, "XX-000-ZZ");

    /* ── Scénario 6 : remplissage intensif ── */
    printf("=== Scénario 6 : Remplissage du parking ===\n");
    char immat[MAX_IMMAT + 1];
    for (int i = 0; i < 15; i++) {
        snprintf(immat, sizeof(immat), "T%02d-SIM", i);
        parking_entree(&parc, immat);
    }

    /* Tentative d'entrée sur parking plein */
    printf("\n=== Scénario 7 : Parking plein ===\n");
    parking_entree(&parc, "PLEIN-XX");

    parking_afficher_etat(&parc);

    /* ── Statistiques finales ── */
    parking_afficher_stats(&parc);

    return 0;
}
