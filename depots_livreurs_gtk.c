#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define F_VILLES "villes.txt"      
#define F_DEPOTS "depots.txt"     
#define F_LIVR   "livreurs.txt"    

#define MAX_ENTREES 200


typedef struct {
    int id;
    char ville[50];
} Depot;

typedef struct {
    int id;
    char nom[50];
    int depot;
    long nb;          
} Livreur;

char villes[100][50];
int nb_villes = 0;

Depot depots[MAX_ENTREES];
int nb_depots = 0;

Livreur livreurs[MAX_ENTREES];
int nb_livreurs = 0;



void charger_villes(void){
    nb_villes = 0;
    FILE *f = fopen(F_VILLES, "r");
    if(!f) return;
    char ligne[100], nom[50];
    while(nb_villes < 100 && fgets(ligne, sizeof(ligne), f)){
        if(sscanf(ligne, "%49[^|\r\n]", nom) == 1){
            strcpy(villes[nb_villes++], nom);
        }
    }
    fclose(f);
}

void charger_depots(void){
    nb_depots = 0;
    FILE *f = fopen(F_DEPOTS, "r");
    if(!f) return;
    char ligne[200], ville[50];
    int id;
    while(nb_depots < MAX_ENTREES && fgets(ligne, sizeof(ligne), f)){
        if(sscanf(ligne, "%d|%49[^|\r\n]", &id, ville) == 2){
            depots[nb_depots].id = id;
            strcpy(depots[nb_depots].ville, ville);
            nb_depots++;
        }
    }
    fclose(f);
}

void sauvegarder_depots(void){
    FILE *f = fopen(F_DEPOTS, "w");
    if(!f) return;
    for(int i = 0; i < nb_depots; i++){
        fprintf(f, "%d|%s\n", depots[i].id, depots[i].ville);
    }
    fclose(f);
}

void charger_livreurs(void){
    nb_livreurs = 0;
    FILE *f = fopen(F_LIVR, "r");
    if(!f) return;
    char ligne[200], nom[50];
    int id, depot;
    long nb;
    while(nb_livreurs < MAX_ENTREES && fgets(ligne, sizeof(ligne), f)){
        if(sscanf(ligne, "%d|%49[^|]|%d|%ld", &id, nom, &depot, &nb) == 4){
            livreurs[nb_livreurs].id = id;
            strcpy(livreurs[nb_livreurs].nom, nom);
            livreurs[nb_livreurs].depot = depot;
            livreurs[nb_livreurs].nb = nb;
            nb_livreurs++;
        }
    }
    fclose(f);
}

void sauvegarder_livreurs(void){
    FILE *f = fopen(F_LIVR, "w");
    if(!f) return;
    for(int i = 0; i < nb_livreurs; i++){
        fprintf(f, "%d|%s|%d|%ld\n", livreurs[i].id, livreurs[i].nom, livreurs[i].depot, livreurs[i].nb);
    }
    fclose(f);
}



int depot_existe(int id){
    for(int i = 0; i < nb_depots; i++){
        if(depots[i].id == id) return 1;
    }
    return 0;
}

int livreur_existe(int id){
    for(int i = 0; i < nb_livreurs; i++){
        if(livreurs[i].id == id) return 1;
    }
    return 0;
}

int depot_a_des_livreurs(int id){
    for(int i = 0; i < nb_livreurs; i++){
        if(livreurs[i].depot == id) return 1;
    }
    return 0;
}



int lire_entier(const char *texte, int *valeur){
    int len = strlen(texte);
    if(len == 0 || len > 9){
        return 0;
    }
    for(int i = 0; i < len; i++){
        if(!isdigit((unsigned char)texte[i])){
            return 0;
        }
    }
    *valeur = atoi(texte);
    return 1;
}



GtkWidget *d_id, *d_ville, *d_label, *d_grille;
GtkWidget *l_id, *l_nom, *l_depot, *l_label, *l_grille;

void cellule(GtkWidget *grille, const char *texte, int col, int lig){
    gtk_grid_attach(GTK_GRID(grille), gtk_label_new(texte), col, lig, 1, 1);
}

void remplir_villes(void){
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(d_ville));
    for(int i = 0; i < nb_villes; i++){
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(d_ville), villes[i]);
    }
}


void remplir_depots_combo(void){
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(l_depot));
    for(int i = 0; i < nb_depots; i++){
        char txt[100];
        sprintf(txt, "%d - %s", depots[i].id, depots[i].ville);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(l_depot), txt);
    }
}

void afficher_depots(void){
    gtk_container_foreach(GTK_CONTAINER(d_grille), (GtkCallback)gtk_widget_destroy, NULL);
    cellule(d_grille, "ID", 0, 0);
    cellule(d_grille, "Ville", 1, 0);
    for(int i = 0; i < nb_depots; i++){
        char a[20];
        sprintf(a, "%d", depots[i].id);
        cellule(d_grille, a, 0, i + 1);
        cellule(d_grille, depots[i].ville, 1, i + 1);
    }
    gtk_widget_show_all(d_grille);
}

void afficher_livreurs(void){
    gtk_container_foreach(GTK_CONTAINER(l_grille), (GtkCallback)gtk_widget_destroy, NULL);
    cellule(l_grille, "ID", 0, 0);
    cellule(l_grille, "Nom", 1, 0);
    cellule(l_grille, "Depot", 2, 0);
    cellule(l_grille, "Livraisons", 3, 0);
    for(int i = 0; i < nb_livreurs; i++){
        char a[20], b[100], c[30];
        sprintf(a, "%d", livreurs[i].id);
        sprintf(c, "%ld", livreurs[i].nb);
        sprintf(b, "%d", livreurs[i].depot);
        for(int j = 0; j < nb_depots; j++){
            if(depots[j].id == livreurs[i].depot){
                sprintf(b, "%d - %s", depots[j].id, depots[j].ville);
            }
        }
        cellule(l_grille, a, 0, i + 1);
        cellule(l_grille, livreurs[i].nom, 1, i + 1);
        cellule(l_grille, b, 2, i + 1);
        cellule(l_grille, c, 3, i + 1);
    }
    gtk_widget_show_all(l_grille);
}


void actualiser(void){
    charger_depots();
    charger_livreurs();
    remplir_depots_combo();
    afficher_depots();
    afficher_livreurs();
}



void on_ajouter_depot(GtkWidget *w, gpointer d){
    int id;
    charger_depots();
    char *ville = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(d_ville));

    if(!lire_entier(gtk_entry_get_text(GTK_ENTRY(d_id)), &id)){
        gtk_label_set_text(GTK_LABEL(d_label), "Erreur : l'ID doit etre un nombre entier");
    }
    else if(id <= 0){
        gtk_label_set_text(GTK_LABEL(d_label), "Erreur : l'ID doit etre positif");
    }
    else if(ville == NULL){
        gtk_label_set_text(GTK_LABEL(d_label), "Erreur : choisissez une ville");
    }
    else if(depot_existe(id)){
        gtk_label_set_text(GTK_LABEL(d_label), "Erreur : ID deja utilise");
    }
    else if(nb_depots >= MAX_ENTREES){
        gtk_label_set_text(GTK_LABEL(d_label), "Erreur : trop de depots");
    }
    else{
        depots[nb_depots].id = id;
        strcpy(depots[nb_depots].ville, ville);
        nb_depots++;
        sauvegarder_depots();
        gtk_label_set_text(GTK_LABEL(d_label), "Depot ajoute");
        gtk_entry_set_text(GTK_ENTRY(d_id), "");
        actualiser();
    }
    g_free(ville);
}

void on_supprimer_depot(GtkWidget *w, gpointer d){
    int id;
    charger_depots();
    charger_livreurs();
    if(!lire_entier(gtk_entry_get_text(GTK_ENTRY(d_id)), &id)){
        gtk_label_set_text(GTK_LABEL(d_label), "Erreur : l'ID doit etre un nombre entier");
        return;
    }
    if(!depot_existe(id)){
        gtk_label_set_text(GTK_LABEL(d_label), "Erreur : ID introuvable");
        return;
    }
    if(depot_a_des_livreurs(id)){
        gtk_label_set_text(GTK_LABEL(d_label), "Erreur : ce depot a encore des livreurs, supprimez-les d'abord");
        return;
    }
    int j = 0;
    for(int i = 0; i < nb_depots; i++){
        if(depots[i].id != id) depots[j++] = depots[i];
    }
    nb_depots = j;
    sauvegarder_depots();
    gtk_label_set_text(GTK_LABEL(d_label), "Depot supprime");
    gtk_entry_set_text(GTK_ENTRY(d_id), "");
    actualiser();
}



void on_ajouter_livreur(GtkWidget *w, gpointer d){
    int id;
    charger_depots();
    charger_livreurs();
    const char *nom = gtk_entry_get_text(GTK_ENTRY(l_nom));
    int choix = gtk_combo_box_get_active(GTK_COMBO_BOX(l_depot));

    if(!lire_entier(gtk_entry_get_text(GTK_ENTRY(l_id)), &id)){
        gtk_label_set_text(GTK_LABEL(l_label), "Erreur : l'ID doit etre un nombre entier");
    }
    else if(id <= 0 || strlen(nom) == 0 || strlen(nom) >= 50){
        gtk_label_set_text(GTK_LABEL(l_label), "Erreur : donnees invalides");
    }
    else if(strchr(nom, '|')){
        gtk_label_set_text(GTK_LABEL(l_label), "Erreur : le caractere | est interdit");
    }
    else if(choix < 0 || choix >= nb_depots){
        gtk_label_set_text(GTK_LABEL(l_label), "Erreur : choisissez un depot (ajoutez-en un d'abord)");
    }
    else if(livreur_existe(id)){
        gtk_label_set_text(GTK_LABEL(l_label), "Erreur : ID deja utilise");
    }
    else if(nb_livreurs >= MAX_ENTREES){
        gtk_label_set_text(GTK_LABEL(l_label), "Erreur : trop de livreurs");
    }
    else{
        livreurs[nb_livreurs].id = id;
        strcpy(livreurs[nb_livreurs].nom, nom);
        livreurs[nb_livreurs].depot = depots[choix].id;
        livreurs[nb_livreurs].nb = 0;        // le compteur demarre a 0
        nb_livreurs++;
        sauvegarder_livreurs();
        gtk_label_set_text(GTK_LABEL(l_label), "Livreur ajoute");
        gtk_entry_set_text(GTK_ENTRY(l_id), "");
        gtk_entry_set_text(GTK_ENTRY(l_nom), "");
        actualiser();
    }
}

void on_supprimer_livreur(GtkWidget *w, gpointer d){
    int id;
    charger_livreurs();
    if(!lire_entier(gtk_entry_get_text(GTK_ENTRY(l_id)), &id)){
        gtk_label_set_text(GTK_LABEL(l_label), "Erreur : l'ID doit etre un nombre entier");
        return;
    }
    if(!livreur_existe(id)){
        gtk_label_set_text(GTK_LABEL(l_label), "Erreur : ID introuvable");
        return;
    }
    int j = 0;
    for(int i = 0; i < nb_livreurs; i++){
        if(livreurs[i].id != id) livreurs[j++] = livreurs[i];
    }
    nb_livreurs = j;
    sauvegarder_livreurs();
    gtk_label_set_text(GTK_LABEL(l_label), "Livreur supprime");
    gtk_entry_set_text(GTK_ENTRY(l_id), "");
    actualiser();
}

void on_actualiser(GtkWidget *w, gpointer d){
    actualiser();
}

//// ---------- fenetre ----------

GtkWidget *page_depots(void){
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(box), 8);

    d_id = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(d_id), "ID du depot");
    d_ville = gtk_combo_box_text_new();
    GtkWidget *b1 = gtk_button_new_with_label("Ajouter le depot");
    GtkWidget *b2 = gtk_button_new_with_label("Supprimer (par ID)");
    g_signal_connect(b1, "clicked", G_CALLBACK(on_ajouter_depot), NULL);
    g_signal_connect(b2, "clicked", G_CALLBACK(on_supprimer_depot), NULL);
    d_grille = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(d_grille), 30);
    d_label = gtk_label_new("");

    gtk_container_add(GTK_CONTAINER(box), d_id);
    gtk_container_add(GTK_CONTAINER(box), d_ville);
    gtk_container_add(GTK_CONTAINER(box), b1);
    gtk_container_add(GTK_CONTAINER(box), b2);
    gtk_container_add(GTK_CONTAINER(box), d_grille);
    gtk_container_add(GTK_CONTAINER(box), d_label);
    return box;
}

GtkWidget *page_livreurs(void){
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(box), 8);

    l_id = gtk_entry_new();   gtk_entry_set_placeholder_text(GTK_ENTRY(l_id), "ID du livreur");
    l_nom = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(l_nom), "Nom");
    l_depot = gtk_combo_box_text_new();
    GtkWidget *b1 = gtk_button_new_with_label("Ajouter le livreur");
    GtkWidget *b2 = gtk_button_new_with_label("Supprimer (par ID)");
    g_signal_connect(b1, "clicked", G_CALLBACK(on_ajouter_livreur), NULL);
    g_signal_connect(b2, "clicked", G_CALLBACK(on_supprimer_livreur), NULL);
    l_grille = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(l_grille), 30);
    l_label = gtk_label_new("");

    gtk_container_add(GTK_CONTAINER(box), l_id);
    gtk_container_add(GTK_CONTAINER(box), l_nom);
    gtk_container_add(GTK_CONTAINER(box), l_depot);
    gtk_container_add(GTK_CONTAINER(box), b1);
    gtk_container_add(GTK_CONTAINER(box), b2);
    gtk_container_add(GTK_CONTAINER(box), l_grille);
    gtk_container_add(GTK_CONTAINER(box), l_label);
    return box;
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);
    charger_villes();

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Depots et livreurs");
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(win), box);

    // deux onglets : depots / livreurs
    GtkWidget *onglets = gtk_notebook_new();
    gtk_notebook_append_page(GTK_NOTEBOOK(onglets), page_depots(),   gtk_label_new("Depots"));
    gtk_notebook_append_page(GTK_NOTEBOOK(onglets), page_livreurs(), gtk_label_new("Livreurs"));
    GtkWidget *b_act = gtk_button_new_with_label("Actualiser");
    g_signal_connect(b_act, "clicked", G_CALLBACK(on_actualiser), NULL);
    gtk_container_add(GTK_CONTAINER(box), onglets);
    gtk_container_add(GTK_CONTAINER(box), b_act);

    remplir_villes();
    if(nb_villes == 0){
        gtk_label_set_text(GTK_LABEL(d_label), "Attention : villes.txt est introuvable ou vide");
    }
    actualiser();
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}
