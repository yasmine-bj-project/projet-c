#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define F_RES "ressources.txt"
#define F_BEN "beneficiaires.txt"
#define F_DEM "demandes.txt"
#define F_OPS "operations.txt"


typedef struct Ressource{
    int id;
    char nom[50];
    int stock;
    struct Ressource *next;
}Ressource;

Ressource *tete_res = NULL;

void liberer_res(void){
    while(tete_res){
        Ressource *p = tete_res;
        tete_res = tete_res->next;
        free(p);
    }
}

void charger_res(void){
    liberer_res();
    FILE *f = fopen(F_RES, "r");
    if(f == NULL) return;
    int id, stock;
    char nom[50];
    Ressource *dernier = NULL;
    while(fscanf(f, "%d|%49[^|]|%d\n", &id, nom, &stock) == 3){
        Ressource *r = malloc(sizeof(Ressource));
        r->id = id;
        strcpy(r->nom, nom);
        r->stock = stock;
        r->next = NULL;
        if(dernier == NULL) tete_res = r;
        else dernier->next = r;
        dernier = r;
    }
    fclose(f);
}

void sauvegarder_res(void){
    FILE *f = fopen(F_RES, "w");
    if(f == NULL) return;
    for(Ressource *r = tete_res; r; r = r->next){
        fprintf(f, "%d|%s|%d\n", r->id, r->nom, r->stock);
    }
    fclose(f);
}

Ressource *res_trouver(int id){
    for(Ressource *r = tete_res; r; r = r->next){
        if(r->id == id) return r;
    }
    return NULL;
}


int beneficiaire_nom(int id, char nom[]){
    FILE *f = fopen(F_BEN, "r");
    if(f == NULL) return 0;
    int i;
    char n[50], ligne[500];
    while(fgets(ligne, sizeof(ligne), f)){
        if(sscanf(ligne, "%d|%49[^|\n]", &i, n) == 2 && i == id){
            strcpy(nom, n);
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}


typedef struct Demande{
    char beneficiaire[50];
    char res[50];
    int qte;
    int etat;              
    struct Demande *next;
}Demande;

typedef struct File{
    Demande *tete;         
    Demande *queue;        
}File;

File file = {NULL, NULL};

void enfiler(const char *beneficiaire, const char *res, int qte, int etat){
    Demande *d = malloc(sizeof(Demande));
    strcpy(d->beneficiaire, beneficiaire);
    strcpy(d->res, res);
    d->qte = qte;
    d->etat = etat;
    d->next = NULL;
    if(file.queue == NULL){
        file.tete = d;                
    }
    else{
        file.queue->next = d;
    }
    file.queue = d;
}

void vider_file(void){
    Demande *d = file.tete;
    while(d){
        Demande *suivant = d->next;
        free(d);
        d = suivant;
    }
    file.tete = NULL;
    file.queue = NULL;
}

void dem_sauvegarder(void){
    FILE *f = fopen(F_DEM, "w");
    if(f == NULL) return;
    for(Demande *d = file.tete; d; d = d->next){
        fprintf(f, "%s|%s|%d|%d\n", d->beneficiaire, d->res, d->qte, d->etat);
    }
    fclose(f);
}

void dem_charger(void){
    FILE *f = fopen(F_DEM, "r");
    if(f == NULL) return;
    char b[50], r[50];
    int q, e;
    while(fscanf(f, "%49[^|]|%49[^|]|%d|%d\n", b, r, &q, &e) == 4){
        enfiler(b, r, q, e);
    }
    fclose(f);
}


GtkWidget *win, *e_ben, *e_res, *e_qte, *label, *grille;

void afficher(void){
    gtk_container_foreach(GTK_CONTAINER(grille), (GtkCallback)gtk_widget_destroy, NULL);
    char *titres[] = {"Beneficiaire", "Commande", "Etat"};
    for(int i = 0; i < 3; i++){
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(titres[i]), i, 0, 1, 1);
    }
    int ligne = 1;
    char cmd[120];

    for(Demande *d = file.tete; d; d = d->next){
        sprintf(cmd, "%d x %s", d->qte, d->res);
        const char *etat = "Refuse : stock insuffisant";
        if(d->etat == 1) etat = "Confirme";
        else if(d->etat == 2) etat = "Annule";
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(d->beneficiaire), 0, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(cmd),             1, ligne, 1, 1);
        gtk_grid_attach(GTK_GRID(grille), gtk_label_new(etat),            2, ligne, 1, 1);
        ligne++;
    }
    gtk_widget_show_all(grille);
}

void on_ajouter(GtkWidget *w, gpointer d){
    int b = atoi(gtk_entry_get_text(GTK_ENTRY(e_ben)));
    int r = atoi(gtk_entry_get_text(GTK_ENTRY(e_res)));
    int q = atoi(gtk_entry_get_text(GTK_ENTRY(e_qte)));
    char nomb[50];

    if(b <= 0 || r <= 0 || q <= 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : donnees invalides");
        return;
    }
    if(beneficiaire_nom(b, nomb) == 0){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : beneficiaire introuvable");
        return;
    }
    vider_file();                          
    dem_charger();                          
    charger_res();                          
    Ressource *res = res_trouver(r);
    if(res == NULL){
        gtk_label_set_text(GTK_LABEL(label), "Erreur : ressource introuvable");
        return;
    }

    if(res->stock < q){                    
        enfiler(nomb, res->nom, q, 0);
        gtk_label_set_text(GTK_LABEL(label), "Refuse : stock insuffisant");
    }
    else{
        res->stock -= q;                   
        sauvegarder_res();
        if(res->stock == 0){               
            char cmd[50];
            sprintf(cmd, "alert.exe %d", res->id);
            g_spawn_command_line_async(cmd, NULL);
        }
        enfiler(nomb, res->nom, q, 1);
        gtk_label_set_text(GTK_LABEL(label), "Confirme");

        FILE *f = fopen(F_OPS, "a");
        if(f){
            fprintf(f, "%d|%d|%d\n", b, r, q);
            fclose(f);
        }
    }
    dem_sauvegarder();

    gtk_entry_set_text(GTK_ENTRY(e_ben), "");
    gtk_entry_set_text(GTK_ENTRY(e_res), "");
    gtk_entry_set_text(GTK_ENTRY(e_qte), "");
    afficher();
}

void on_supprimer_tout(GtkWidget *w, gpointer d){
    if(file.tete == NULL){
        gtk_label_set_text(GTK_LABEL(label), "Aucune demande a supprimer");
        return;
    }
    GtkWidget *dlg = gtk_message_dialog_new(GTK_WINDOW(win), GTK_DIALOG_MODAL,
                         GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO,
                         "Supprimer toutes les demandes affichees ?");
    int reponse = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
    if(reponse != GTK_RESPONSE_YES){
        return;
    }
    vider_file();                          
    dem_sauvegarder();                     
    gtk_label_set_text(GTK_LABEL(label), "Toutes les demandes ont été supprimées");
    afficher();
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);
    dem_charger();

    win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Gestion des demandes");
    gtk_window_set_default_size(GTK_WINDOW(win), 450, 400);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(win), box);

    e_ben = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(e_ben), "ID beneficiaire");
    e_res = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(e_res), "ID ressource");
    e_qte = gtk_entry_new();  gtk_entry_set_placeholder_text(GTK_ENTRY(e_qte), "Quantite");

    GtkWidget *b1 = gtk_button_new_with_label("Ajouter");
    GtkWidget *b2 = gtk_button_new_with_label("Supprimer toutes les demandes");
    g_signal_connect(b1, "clicked", G_CALLBACK(on_ajouter), NULL);
    g_signal_connect(b2, "clicked", G_CALLBACK(on_supprimer_tout), NULL);

    grille = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grille), 30);
    label = gtk_label_new("");

    gtk_container_add(GTK_CONTAINER(box), e_ben);
    gtk_container_add(GTK_CONTAINER(box), e_res);
    gtk_container_add(GTK_CONTAINER(box), e_qte);
    gtk_container_add(GTK_CONTAINER(box), b1);
    gtk_container_add(GTK_CONTAINER(box), b2);
    gtk_container_add(GTK_CONTAINER(box), grille);
    gtk_container_add(GTK_CONTAINER(box), label);

    afficher();
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}