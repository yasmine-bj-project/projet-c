#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>



int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);
    if(argc < 2){
        return 1;
    }
    int id_cherche = atoi(argv[1]);

    FILE *f = fopen("ressources.txt", "r");
    if(f == NULL){
        return 1;
    }
    int id, stock;
    char nom[50];
    while(fscanf(f, "%d|%49[^|]|%d\n", &id, nom, &stock) == 3){
        if(id == id_cherche && stock == 0){
            GtkWidget *dlg = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                                 GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
                                 "ALERTE : le stock de %s  (ID %d)  est a 0", nom, id);
            gtk_window_set_title(GTK_WINDOW(dlg), "Alerte stock");
            gtk_dialog_run(GTK_DIALOG(dlg));
        }
    }
    fclose(f);
    return 0;
}