#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FICHIER "distributions.txt"

typedef struct Stat {
    char nom[50];
    int total;
    struct Stat *next;
} Stat;

Stat *res = NULL, *ben = NULL;
GtkWidget *label;

void ajouter(Stat **tete, const char *nom, int qte) {
    for (Stat *p = *tete; p; p = p->next) {
        if (strcmp(p->nom, nom) == 0) {
            p->total += qte;
            return;
        }
    }
    Stat *n = malloc(sizeof(Stat));
    if (n == NULL) return;
    strcpy(n->nom, nom);
    n->total = qte;
    n->next = *tete;
    *tete = n;
}

Stat *trier(Stat *tete) {
    Stat *trie = NULL;
    while (tete) {
        Stat *cur = tete;
        tete = tete->next;
        if (trie == NULL || cur->total > trie->total) {
            cur->next = trie;
            trie = cur;
        } else {
            Stat *p = trie;
            while (p->next && p->next->total >= cur->total)
                p = p->next;
            cur->next = p->next;
            p->next = cur;
        }
    }
    return trie;
}

void liberer(Stat *tete) {
    while (tete) {
        Stat *suivant = tete->next;
        free(tete);
        tete = suivant;
    }
}

void section(GString *s, const char *titre, Stat *tete) {
    g_string_append_printf(s, "%s\n", titre);
    if (tete == NULL) g_string_append(s, "  (aucune distribution traitee)\n");
    int i = 1;
    for (Stat *p = tete; p; p = p->next)
        g_string_append_printf(s, "  %d. %s : %d\n", i++, p->nom, p->total);
}

void actualiser(void) {
    liberer(res);  res = NULL;
    liberer(ben);  ben = NULL;

    FILE *f = fopen(FICHIER, "r");
    if (f != NULL) {
        char ligne[500], b[50], r[50];
        int q;
        while (fgets(ligne, sizeof ligne, f)) {
            if (sscanf(ligne, "%49[^|]|%49[^|]|%d", b, r, &q) == 3) {
                ajouter(&res, r, q);
                ajouter(&ben, b, q);
            }
        }
        fclose(f);
    }

    res = trier(res);
    ben = trier(ben);

    GString *s = g_string_new("");
    section(s, "Ressources les plus commandees :", res);
    g_string_append(s, "\n");
    section(s, "Quantites demandees par beneficiaire :", ben);

    if (ben != NULL) {
        long somme = 0;
        int nb = 0;
        for (Stat *p = ben; p; p = p->next) {
            somme += p->total;
            nb++;
        }
        g_string_append_printf(s, "\nMoyenne par beneficiaire : %.1f\n", (double)somme / nb);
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

    liberer(res);
    liberer(ben);
    return 0;
}
