#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FICHIER "distributions.txt"
#define MAX_STATS 500

typedef struct {
    char nom[50];
    int total;
} Stat;

Stat res[MAX_STATS], ben[MAX_STATS];
int n_res, n_ben;
GtkWidget *label;

// ajoute qte au total de "nom" (le cree s'il n'existe pas)
void ajouter(Stat t[], int *n, const char *nom, int qte) {
    for (int i = 0; i < *n; i++) {
        if (strcmp(t[i].nom, nom) == 0) {
            t[i].total += qte;
            return;
        }
    }
    if (*n < MAX_STATS) {
        strcpy(t[*n].nom, nom);
        t[*n].total = qte;
        (*n)++;
    }
}

// tri decroissant par total
int comparer(const void *a, const void *b) {
    return ((Stat *)b)->total - ((Stat *)a)->total;
}

// ajoute une section "titre + liste" au texte
void section(GString *s, const char *titre, Stat t[], int n) {
    g_string_append_printf(s, "%s\n", titre);
    if (n == 0) g_string_append(s, "  (aucune distribution traitee)\n");
    for (int i = 0; i < n; i++)
        g_string_append_printf(s, "  %d. %s : %d\n", i + 1, t[i].nom, t[i].total);
}

void actualiser(void) {
    n_res = n_ben = 0;

    FILE *f = fopen(FICHIER, "r");
    if (f != NULL) {
        char ligne[500], b[50], r[50];
        int q;
        while (fgets(ligne, sizeof ligne, f)) {
            if (sscanf(ligne, "%49[^|]|%49[^|]|%d", b, r, &q) == 3) {
                ajouter(res, &n_res, r, q);
                ajouter(ben, &n_ben, b, q);
            }
        }
        fclose(f);
    }

    qsort(res, n_res, sizeof(Stat), comparer);
    qsort(ben, n_ben, sizeof(Stat), comparer);

    GString *s = g_string_new("");
    section(s, "Ressources les plus commandees :", res, n_res);
    g_string_append(s, "\n");
    section(s, "Quantites demandees par beneficiaire :", ben, n_ben);

    if (n_ben > 0) {
        long somme = 0;
        for (int i = 0; i < n_ben; i++) somme += ben[i].total;
        g_string_append_printf(s, "\nMoyenne par beneficiaire : %.1f\n", (double)somme / n_ben);
    }

    gtk_label_set_text(GTK_LABEL(label), s->str);
    g_string_free(s, TRUE);
}

void on_actualiser(GtkWidget *w, gpointer d) {
    actualiser();
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Statistiques");
    gtk_window_set_default_size(GTK_WINDOW(win), 450, 400);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(box), 10);
    gtk_container_add(GTK_CONTAINER(win), box);

    GtkWidget *bouton = gtk_button_new_with_label("Actualiser");
    g_signal_connect(bouton, "clicked", G_CALLBACK(on_actualiser), NULL);

    label = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(label), 0);
    gtk_label_set_yalign(GTK_LABEL(label), 0);

    gtk_box_pack_start(GTK_BOX(box), bouton, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);

    actualiser();
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}