#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Luodaan node-rakenne.
struct Node {
	// Luodaan muuttuja, joka sisältää tekstirivin.
    char *line;
	// Luodaan muuttuja, joka sisältää viittauksen seuraavaan nodeen.
    struct Node *next;
};


int main(int argc, char *argv[]) {
	// Asetetaan input ja output oletuksena stdin ja stdout.
    FILE *input = stdin;
    FILE *output = stdout;
    
	// Tulostetaan virhe, jos käyttäjä antaa enemmän kuin 3 argumenttia.
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }
    
	// Tulostetaan virhe, jos käyttäjän antamat input- ja output-tiedostot ovat samat.
    if (argc == 3) {
        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }
        
		// Avataan output tiedosto kirjoitusoikeudella.
        output = fopen(argv[2], "w");
		// Tulostetaan virhe, jos tiedostoa ei saada auki.
        if (output == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
    }
    
    if (argc >= 2) {
		// Avataan input-tiedosto lukuoikeudella.
        input = fopen(argv[1], "r");
		// Tulostetaan virhe, jos tiedostoa ei saada auki.
        if (input == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }
    
	// Luodaan linked listin pää.
    struct Node *head = NULL;
    
    char *lineptr = NULL;
    size_t n = 0;
    
	// Käynnistetään silmukka, joka pyörii, kunnes tiedoston loppu on saavutettu. lineptr-muuttujaan tallennetaan tekstiä rivi kerrallaan.
    while (getline(&lineptr, &n, input) != -1) {
        
		// Varataan tilaa muistista uudelle nodelle.
        struct Node *new_node = malloc(sizeof(struct Node));
		// Tulostetaan virhe, jos muistin varaus epäonnistui.
        if (new_node == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        
		// Tallennetaan lineptr-muuttujan arvo nodeen.
        new_node->line = strdup(lineptr);
        if (new_node->line == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        
		// Laitetaan node viittaamaan päähän.
        new_node->next = head;
		// Vaihdetaan node uudeksi pääksi.
        head = new_node;
    }
	// Vapautetaan lineptr-muuttujalle varattu muisti.
    free(lineptr);
    
	// Luodaan osoitin osoittamaan linked listin päähän.
    struct Node *current = head;
	
	// Silmukka pyörii kunnes linked list on käyty läpi.
    while (current != NULL) {
		// Tulostetaan osoittimen osoittaman noden sisältämä teksti.
        fprintf(output, "%s", current->line);
		// Siirretään osoitin seuraavaan nodeen.
        current = current->next;
    }
    
	// Luodaan väliaikainen muuttuja.
    struct Node *temp;
	// Käydään lista läpi silmukassa ja tyhjennetään se muistista.
    while (head != NULL) {
		// Tallennetaan pää väliaikaiseen muuttujaan.
        temp = head;
		// Asetetaan seuraava node pääksi.
        head = head->next;
		// Vapautetaan väliaikaisen muuttujan sisältämän noden sisältämä teksti.
        free(temp->line);
		// Vapautetaan väliaikainen muuttuja.
        free(temp);
    }
    
	// Suljetaan tiedostot, jos niitä käytettiin.
    if (input != stdin) fclose(input);
    if (output != stdout) fclose(output);
    
    return 0;
}