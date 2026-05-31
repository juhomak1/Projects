#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	// Tarkistetaan, että käyttäjä antoi tiedoston
	if (argc < 2) {
		return 1;
	};
	
	for (int i=1; i<argc; i++) {
		// Avataan käyttäjän antama tiedosto.
		FILE *fp = fopen(argv[i], "r");
		// Tulostetaan virhe, jos tiedostoa ei saada auki.
		if (fp == NULL) {
			printf("my-cat: cannot open file\n");
			exit(1);
		};
		
		// Varataan muistista tilaa kopioitavalle tekstille.
		char buffer[1024];
		// Kopioidaan teksti.
		while (fgets(buffer, sizeof(buffer), fp) != NULL) {
			printf("%s", buffer);
		};
		// Suljetaan tiedosto.
		fclose(fp);
	}
	return 0;
};