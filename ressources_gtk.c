#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>


#define F_RES "ressources.txt"


typedef struct Ressource{
    int id;
    char nom[50];
    int stock;
    struct Ressource *next;
}Ressource;

Ressource *tete = NULL;


int control_id(int id){
    for(Ressource *r = tete; r; r = r->next){
        if(r->id == id){
            return 0;
        }
    }
    return 1;
}


int res_ajouter(int id, char nom[], int stock){
    if(control_id(id)==0){
        return 0;
    }
    Ressource *r = malloc(sizeof(Ressource));
    if(r == NULL){
        return 0;
    }
    r->id = id;
    strcpy(r->nom, nom);
    r->stock = stock;
    r->next = NULL;

    if(tete == NULL || id < tete->id){
        r->next = tete;
        tete = r;
    }
    else{
        Ressource *p = tete;
        while(p->next != NULL && p->next->id < id){
            p = p->next;
        }
        r->next = p->next;
        p->next = r;
    }
    return 1;
}


void sauvegarder(void)
{
    FILE *f = fopen(F_RES, "w");
    if (!f){
        return;
    }
    for(Ressource *r = tete; r; r = r->next){
        fprintf(f, "%d|%s|%d\n", r->id, r->nom, r->stock);
    }
    fclose(f);
}

int res_supprimer(int id)
{
    Ressource *prec = NULL, *cur = tete;
    while (cur && cur->id != id){
        prec = cur;
        cur = cur->next;
    }
    if(cur==NULL){
        return 0;
    }
    if(prec!=NULL){
        prec->next = cur->next;
    }
    else{
        tete = cur->next;
    }
    free(cur);
    sauvegarder();
    return 1;
}


void charger(void)
{
    FILE *f = fopen(F_RES, "r");
    if(f==NULL){
        return;
    }
    int id, stock;
    char nom[50];
    while (fscanf(f, "%d|%49[^|]|%d\n", &id, nom, &stock) == 3){
        res_ajouter(id, nom, stock);
    }
    fclose(f);
}


void liberer(void)
{
    Ressource *cur = tete;
    while(cur){
        Ressource *suivant = cur->next;
        free(cur);
        cur = suivant;
    }
    tete = NULL;
}


GtkWidget *e_id, *e_nom, *e_stock, *label, *grille;

void afficher(void)
{
    gtk_container_foreach(GTK_CONTAINER(grille), (GtkCallback)gtk_widget_destroy, NULL);
    char *titres[] = {"ID", "Nom", "Stock"};
    for(int i = 0; i < 3; i++){
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(titres[i]), i, 0, 1, 1);
    }
    int ligne = 1;
    for(Ressource *r = tete; r; r = r->next){
        char a[20], c[20];
        sprintf(a, "%d", r->id);
        sprintf(c, "%d", r->stock);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(a),      0, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(r->nom), 1, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(c),      2, ligne, 1, 1);
        ligne++;
    }
    gtk_widget_show_all(grille);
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

void on_ajouter(GtkWidget *w, gpointer d)
{
    int id, stock;
    char *nom = (char *)gtk_entry_get_text(GTK_ENTRY(e_nom));
    if(!lire_entier(gtk_entry_get_text(GTK_ENTRY(e_id)), &id) ||
       !lire_entier(gtk_entry_get_text(GTK_ENTRY(e_stock)), &stock)){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : ID et stock doivent être des entiers positifs (max 9 chiffres)");
    }
    else if(id <= 0 || strlen(nom) == 0 || strlen(nom) >= 50 || stock < 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : données invalides");
    }
    else if(strchr(nom, '|')){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : le caractère | est interdit");
    }
    else if(res_ajouter(id, nom, stock) == 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : ID déjà utilisé ou memoire insuffisante");
    }
    else{
        sauvegarder();
        gtk_label_set_text(GTK_LABEL(label), "Ressource ajoutée");
        gtk_entry_set_text(GTK_ENTRY(e_id), "");
        gtk_entry_set_text(GTK_ENTRY(e_nom), "");
        gtk_entry_set_text(GTK_ENTRY(e_stock), "");
        afficher();
    }
}

void on_supprimer(GtkWidget *w, gpointer d)
{
    int id;
    if(!lire_entier(gtk_entry_get_text(GTK_ENTRY(e_id)), &id)){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : l'ID doit être un entier positif (max 9 chiffres)");
    }
    else if(res_supprimer(id) == 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : ID introuvable");
    }
    else{
        gtk_label_set_text(GTK_LABEL(label), "Ressource supprimée");
        afficher();
    }
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);
    charger();

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(win), box);
    e_id = gtk_entry_new();     gtk_entry_set_placeholder_text(GTK_ENTRY(e_id), "ID");
    e_nom = gtk_entry_new();    gtk_entry_set_placeholder_text(GTK_ENTRY(e_nom), "Nom");
    e_stock = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(e_stock), "Stock");
    GtkWidget *b1 = gtk_button_new_with_label("Ajouter");
    GtkWidget *b2 = gtk_button_new_with_label("Supprimer (par ID)");
    g_signal_connect(b1, "clicked", G_CALLBACK(on_ajouter), NULL);
    g_signal_connect(b2, "clicked", G_CALLBACK(on_supprimer), NULL);
    grille = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grille), 30);
    label = gtk_label_new("");
    gtk_container_add(GTK_CONTAINER(box), e_id);
    gtk_container_add(GTK_CONTAINER(box), e_nom);
    gtk_container_add(GTK_CONTAINER(box), e_stock);
    gtk_container_add(GTK_CONTAINER(box), b1);
    gtk_container_add(GTK_CONTAINER(box), b2);
    gtk_container_add(GTK_CONTAINER(box), grille);
    gtk_container_add(GTK_CONTAINER(box), label);

    afficher();
    gtk_widget_show_all(win);
    gtk_main();
    liberer();
    return 0;
}
