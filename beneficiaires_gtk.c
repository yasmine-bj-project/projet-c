#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define F_BEN "beneficiaires.txt"
#define F_VILLES "villes.txt"


typedef struct Beneficiaire{
    int id;
    char nom[50];
    int livraison;
    char localisation[100];
    struct Beneficiaire *gauche, *droite;
}Beneficiaire;

Beneficiaire *racine = NULL;


Beneficiaire *ben_chercher(Beneficiaire *n, int id){
    if(n == NULL){
        return NULL;
    }
    if(id == n->id){
        return n;
    }
    if(id < n->id){
        return ben_chercher(n->gauche, id);
    }
    return ben_chercher(n->droite, id);
}

Beneficiaire *ben_inserer(Beneficiaire *n, Beneficiaire *b){
    if(n == NULL){
        return b;
    }
    if(b->id < n->id){
        n->gauche = ben_inserer(n->gauche, b);
    }
    else{
        n->droite = ben_inserer(n->droite, b);
    }
    return n;
}

int ben_ajouter(int id, char nom[], int livraison, char loc[]){
    if(ben_chercher(racine, id) != NULL){
        return 0;
    }
    Beneficiaire *b = malloc(sizeof(Beneficiaire));
    if(b == NULL){
        return 0;
    }
    b->id = id;
    strcpy(b->nom, nom);
    b->livraison = livraison;
    strcpy(b->localisation, loc);
    b->gauche = NULL;
    b->droite = NULL;
    racine = ben_inserer(racine, b);
    return 1;
}

void ben_ecrire(Beneficiaire *n, FILE *f){
    if(n == NULL){
        return;
    }
    char *texte;
    if(strlen(n->localisation) != 0){
        texte = n->localisation;
    }
    else{
        texte = "-";
    }
    fprintf(f, "%d|%s|%d|%s\n", n->id, n->nom, n->livraison, texte);
    ben_ecrire(n->gauche, f);
    ben_ecrire(n->droite, f);
}

void sauvegarder(void){
    FILE *f = fopen(F_BEN, "w");
    if(f == NULL){
        return;
    }
    ben_ecrire(racine, f);
    fclose(f);
}

void charger(void){
    FILE *f = fopen(F_BEN, "r");
    if(f == NULL){
        return;
    }
    char ligne[300], nom[50], loc[100];
    int id, livraison;
    while(fgets(ligne, sizeof(ligne), f)){
        if(sscanf(ligne, "%d|%49[^|]|%d|%99[^\r\n]", &id, nom, &livraison, loc) == 4){
            if(strcmp(loc, "-") == 0){
                strcpy(loc, "");
            }
            ben_ajouter(id, nom, livraison, loc);
        }
    }
    fclose(f);
}

void copier(Beneficiaire *b, Beneficiaire *a){
    b->id = a->id;
    strcpy(b->nom, a->nom);
    b->livraison = a->livraison;
    strcpy(b->localisation, a->localisation);
}

Beneficiaire *nouvel_arbre = NULL;


void recopier_sans(Beneficiaire *n, int id){
    if(n == NULL) return;
    if(n->id != id){
        Beneficiaire *b = malloc(sizeof(Beneficiaire));
        copier(b, n);
        b->gauche = NULL;
        b->droite = NULL;
        nouvel_arbre = ben_inserer(nouvel_arbre, b);
    }
    recopier_sans(n->gauche, id);
    recopier_sans(n->droite, id);
}

void liberer(Beneficiaire *n){
    if(n == NULL) return;
    liberer(n->gauche);
    liberer(n->droite);
    free(n);
}

int ben_supprimer(int id){
    if(ben_chercher(racine, id) == NULL){
        return 0;
    }
    nouvel_arbre = NULL;
    recopier_sans(racine, id);
    liberer(racine);
    racine = nouvel_arbre;
    sauvegarder();
    return 1;
}



GtkWidget *e_id, *e_nom, *chk_livraison, *combo_loc, *label, *grille;
int ligne;

void cellule(char *texte, int col, int lig){
    gtk_grid_attach(GTK_GRID(grille), gtk_label_new(texte), col, lig, 1, 1);
}

void remplir(Beneficiaire *n){
    if(n == NULL) return;
    remplir(n->gauche);
    char a[20];
    sprintf(a, "%d", n->id);
    cellule(a, 0, ligne);
    cellule(n->nom, 1, ligne);
    cellule(n->livraison ? "Oui" : "Non", 2, ligne);
    cellule(n->livraison ? n->localisation : "-", 3, ligne);
    ligne++;
    remplir(n->droite);
}

void afficher(void){
    gtk_container_foreach(GTK_CONTAINER(grille), (GtkCallback)gtk_widget_destroy, NULL);
    char *titres[] = {"ID", "Nom", "Livraison", "Localisation"};
    for(int i = 0; i < 4; i++){
        cellule(titres[i], i, 0);
    }
    ligne = 1;
    remplir(racine);
    gtk_widget_show_all(grille);
}

int charger_villes_combo(void){
    FILE *f = fopen(F_VILLES, "r");
    if(f == NULL){
        return 0;
    }
    char ville[100];
    int nb = 0;
    while(fgets(ville, sizeof(ville), f)){
        ville[strcspn(ville, "\r\n")] = '\0';
        if(strlen(ville) > 0){
            gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_loc), ville);
            nb++;
        }
    }
    fclose(f);
    return nb;
}

void on_livraison(GtkWidget *w, gpointer d){
    gboolean coche = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(chk_livraison));
    gtk_widget_set_sensitive(combo_loc, coche);
    if(!coche){
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_loc), -1);
    }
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

void on_ajouter(GtkWidget *w, gpointer d){
    int id = 0;
    char *nom = (char *)gtk_entry_get_text(GTK_ENTRY(e_nom));
    char *choix = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo_loc));
    char *loc = (choix != NULL) ? choix : "";
    int livraison = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(chk_livraison)) ? 1 : 0;

    if(!lire_entier(gtk_entry_get_text(GTK_ENTRY(e_id)), &id)){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : l'ID doit être un nombre entier");
    }
    else if(id <= 0 || strlen(nom) == 0 || strlen(nom) >= 50){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : données invalides");
    }
    else if(strchr(nom, '|')){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : le caractère | est interdit");
    }
    else if(livraison == 1 && strlen(loc) == 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : choisissez une ville pour la livraison");
    }
    else if(ben_ajouter(id, nom, livraison, loc) == 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : ID déjà utilise");
    }
    else{
        sauvegarder();
        gtk_label_set_text(GTK_LABEL(label), "Beneficiaire ajoute");
        gtk_entry_set_text(GTK_ENTRY(e_id), "");
        gtk_entry_set_text(GTK_ENTRY(e_nom), "");
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(chk_livraison), FALSE);
        afficher();
    }
    g_free(choix);
}

void on_supprimer(GtkWidget *w, gpointer d){
    int id = 0;
    if(!lire_entier(gtk_entry_get_text(GTK_ENTRY(e_id)), &id)){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : l'ID doit etre un nombre entier");
    }
    else if(ben_supprimer(id) == 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : ID introuvable");
    }
    else{
        gtk_label_set_text(GTK_LABEL(label), "Beneficiaire supprime");
        gtk_entry_set_text(GTK_ENTRY(e_id), "");
        afficher();
    }
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);
    charger();

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Gestion des beneficiaires");
    gtk_window_set_default_size(GTK_WINDOW(win), 600, 450);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(box), 10);
    gtk_container_add(GTK_CONTAINER(win), box);

    e_id = gtk_entry_new();   gtk_entry_set_placeholder_text(GTK_ENTRY(e_id), "ID");
    e_nom = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(e_nom), "Nom");

    chk_livraison = gtk_check_button_new_with_label("Livraison");
    g_signal_connect(chk_livraison, "toggled", G_CALLBACK(on_livraison), NULL);

    combo_loc = gtk_combo_box_text_new();
    gtk_widget_set_sensitive(combo_loc, FALSE);

    GtkWidget *b1 = gtk_button_new_with_label("Ajouter");
    GtkWidget *b2 = gtk_button_new_with_label("Supprimer (par ID)");
    g_signal_connect(b1, "clicked", G_CALLBACK(on_ajouter), NULL);
    g_signal_connect(b2, "clicked", G_CALLBACK(on_supprimer), NULL);

    grille = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grille), 20);
    label = gtk_label_new("");

    gtk_container_add(GTK_CONTAINER(box), e_id);
    gtk_container_add(GTK_CONTAINER(box), e_nom);
    gtk_container_add(GTK_CONTAINER(box), chk_livraison);
    gtk_container_add(GTK_CONTAINER(box), combo_loc);
    gtk_container_add(GTK_CONTAINER(box), b1);
    gtk_container_add(GTK_CONTAINER(box), b2);
    gtk_container_add(GTK_CONTAINER(box), grille);
    gtk_container_add(GTK_CONTAINER(box), label);

    if(charger_villes_combo() == 0){
        gtk_label_set_text(GTK_LABEL(label), "Attention : villes.txt introuvable ou vide");
    }

    afficher();
    gtk_widget_show_all(win);
    gtk_main();
    liberer(racine);
    return 0;
}
