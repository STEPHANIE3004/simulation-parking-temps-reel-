#include "../include/parking.h"

/* ═══════════════════════════════════════════════════════════════════════
 *  parking_init — initialise toutes les places à LIBRE
 * ═══════════════════════════════════════════════════════════════════════ */
void parking_init(Parking *p) {
    p->nb_transactions = 0;
    p->places_libres   = NB_PLACES;

    for (int i = 0; i < NB_PLACES; i++) {
        p->places[i].id            = i + 1;
        p->places[i].niveau        = (i < PLACES_PAR_NIVEAU) ? 1 : 2;
        p->places[i].etat          = LIBRE;
        p->places[i].heure_entree  = 0;
        memset(p->places[i].immatriculation, 0, MAX_IMMAT + 1);
    }

    printf("[INIT] Parking initialisé — %d places sur %d niveaux\n",
           NB_PLACES, NB_NIVEAUX);
}

/* ═══════════════════════════════════════════════════════════════════════
 *  parking_place_libre — renvoie l'id de la première place libre (-1 si plein)
 * ═══════════════════════════════════════════════════════════════════════ */
int parking_place_libre(const Parking *p) {
    for (int i = 0; i < NB_PLACES; i++) {
        if (p->places[i].etat == LIBRE)
            return p->places[i].id;
    }
    return -1;
}

/* ═══════════════════════════════════════════════════════════════════════
 *  calculer_tarif — calcule le montant en euros
 * ═══════════════════════════════════════════════════════════════════════ */
double calculer_tarif(time_t entree, time_t sortie) {
    double duree_heures = difftime(sortie, entree) / 3600.0;
    if (duree_heures < 0.25) duree_heures = 0.25;   /* minimum 15 min */
    return duree_heures * TARIF_HORAIRE;
}

/* ═══════════════════════════════════════════════════════════════════════
 *  parking_entree — assigne une place à un véhicule
 *  Retourne l'id de la place assignée, ou -1 si plein
 * ═══════════════════════════════════════════════════════════════════════ */
int parking_entree(Parking *p, const char *immat) {
    if (p->places_libres == 0) {
        printf("[ENTREE] Parking complet — véhicule %s refusé\n", immat);
        return -1;
    }

    /* Vérifier doublons */
    for (int i = 0; i < NB_PLACES; i++) {
        if (p->places[i].etat == OCCUPE &&
            strcmp(p->places[i].immatriculation, immat) == 0) {
            printf("[ENTREE] Véhicule %s déjà présent (place %d)\n",
                   immat, p->places[i].id);
            return -1;
        }
    }

    int id = parking_place_libre(p);
    Place *pl = &p->places[id - 1];

    pl->etat = OCCUPE;
    strncpy(pl->immatriculation, immat, MAX_IMMAT);
    pl->heure_entree = time(NULL);
    p->places_libres--;

    printf("[ENTREE] %-10s → Place %02d (Niveau %d) | %s",
           immat, pl->id, pl->niveau, ctime(&pl->heure_entree));
    return id;
}

/* ═══════════════════════════════════════════════════════════════════════
 *  parking_sortie — libère la place et calcule la facture
 *  Retourne le montant dû, ou -1.0 si véhicule non trouvé
 * ═══════════════════════════════════════════════════════════════════════ */
double parking_sortie(Parking *p, const char *immat) {
    for (int i = 0; i < NB_PLACES; i++) {
        Place *pl = &p->places[i];
        if (pl->etat == OCCUPE &&
            strcmp(pl->immatriculation, immat) == 0) {

            time_t sortie = time(NULL);
            double montant = calculer_tarif(pl->heure_entree, sortie);

            /* Enregistrer la transaction */
            Transaction *t = &p->historique[p->nb_transactions++];
            t->place_id = pl->id;
            strncpy(t->immatriculation, immat, MAX_IMMAT);
            t->entree  = pl->heure_entree;
            t->sortie  = sortie;
            t->montant = montant;

            afficher_ticket(t);

            /* Libérer la place */
            pl->etat = LIBRE;
            memset(pl->immatriculation, 0, MAX_IMMAT + 1);
            pl->heure_entree = 0;
            p->places_libres++;

            return montant;
        }
    }
    printf("[SORTIE] Véhicule %s non trouvé\n", immat);
    return -1.0;
}

/* ═══════════════════════════════════════════════════════════════════════
 *  parking_reserver — réserve une place spécifique
 * ═══════════════════════════════════════════════════════════════════════ */
void parking_reserver(Parking *p, int place_id) {
    if (place_id < 1 || place_id > NB_PLACES) {
        printf("[RESERVE] ID place invalide : %d\n", place_id);
        return;
    }
    Place *pl = &p->places[place_id - 1];
    if (pl->etat != LIBRE) {
        printf("[RESERVE] Place %d non disponible (état: %d)\n", place_id, pl->etat);
        return;
    }
    pl->etat = RESERVE;
    p->places_libres--;
    printf("[RESERVE] Place %02d réservée\n", place_id);
}

/* ═══════════════════════════════════════════════════════════════════════
 *  afficher_ticket — imprime le ticket de caisse
 * ═══════════════════════════════════════════════════════════════════════ */
void afficher_ticket(const Transaction *t) {
    double duree = difftime(t->sortie, t->entree) / 60.0;
    printf("\n┌─────────────── TICKET DE SORTIE ───────────────┐\n");
    printf("│  Véhicule   : %-34s│\n", t->immatriculation);
    printf("│  Place      : %02d                                │\n", t->place_id);
    printf("│  Entrée     : %s", ctime(&t->entree));
    printf("│  Sortie     : %s", ctime(&t->sortie));
    printf("│  Durée      : %.0f min                            │\n", duree);
    printf("│  MONTANT    : %.2f €                            │\n", t->montant);
    printf("└────────────────────────────────────────────────┘\n\n");
}

/* ═══════════════════════════════════════════════════════════════════════
 *  parking_afficher_etat — vue en temps réel du parking
 * ═══════════════════════════════════════════════════════════════════════ */
void parking_afficher_etat(const Parking *p) {
    printf("\n══════════════ ÉTAT DU PARKING ══════════════\n");
    printf("  Places libres : %d / %d\n\n", p->places_libres, NB_PLACES);

    for (int niv = 1; niv <= NB_NIVEAUX; niv++) {
        printf("  Niveau %d : ", niv);
        for (int i = 0; i < NB_PLACES; i++) {
            if (p->places[i].niveau == niv) {
                switch (p->places[i].etat) {
                    case LIBRE:   printf("[  ] "); break;
                    case OCCUPE:  printf("[XX] "); break;
                    case RESERVE: printf("[RR] "); break;
                }
            }
        }
        printf("\n");
    }
    printf("  Légende : [  ]=Libre  [XX]=Occupé  [RR]=Réservé\n");
    printf("══════════════════════════════════════════════\n\n");
}

/* ═══════════════════════════════════════════════════════════════════════
 *  parking_afficher_stats — statistiques globales
 * ═══════════════════════════════════════════════════════════════════════ */
void parking_afficher_stats(const Parking *p) {
    double total = 0.0;
    for (int i = 0; i < p->nb_transactions; i++)
        total += p->historique[i].montant;

    printf("\n══════════════ STATISTIQUES ══════════════\n");
    printf("  Transactions    : %d\n", p->nb_transactions);
    printf("  Recettes totales: %.2f €\n", total);
    if (p->nb_transactions > 0)
        printf("  Panier moyen    : %.2f €\n", total / p->nb_transactions);
    printf("══════════════════════════════════════════\n\n");
}
