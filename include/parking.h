#ifndef PARKING_H
#define PARKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ─── Configuration ─────────────────────────────────────────────────── */
#define NB_PLACES        20
#define NB_NIVEAUX        2
#define PLACES_PAR_NIVEAU (NB_PLACES / NB_NIVEAUX)
#define MAX_IMMAT        10   /* longueur max immatriculation */
#define TARIF_HORAIRE    2.5  /* euros/heure */

/* ─── Types ─────────────────────────────────────────────────────────── */
typedef enum {
    LIBRE = 0,
    OCCUPE = 1,
    RESERVE = 2
} EtatPlace;

typedef struct {
    int         id;
    int         niveau;
    EtatPlace   etat;
    char        immatriculation[MAX_IMMAT + 1];
    time_t      heure_entree;
} Place;

typedef struct {
    int     place_id;
    char    immatriculation[MAX_IMMAT + 1];
    time_t  entree;
    time_t  sortie;
    double  montant;
} Transaction;

typedef struct {
    Place       places[NB_PLACES];
    Transaction historique[1000];
    int         nb_transactions;
    int         places_libres;
} Parking;

/* ─── Prototypes ─────────────────────────────────────────────────────── */
void    parking_init(Parking *p);
int     parking_entree(Parking *p, const char *immat);
double  parking_sortie(Parking *p, const char *immat);
void    parking_afficher_etat(const Parking *p);
void    parking_afficher_stats(const Parking *p);
int     parking_place_libre(const Parking *p);
void    parking_reserver(Parking *p, int place_id);
double  calculer_tarif(time_t entree, time_t sortie);
void    afficher_ticket(const Transaction *t);

#endif /* PARKING_H */
