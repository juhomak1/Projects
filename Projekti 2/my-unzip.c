#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	// Tarkistetaan, että käyttäjä antoi tiedoston.
	if (argc < 2) {
		printf("my-unzip: file1 [file2 ...]\n");
		exit(1);
	}
	
	for (int i = 1; i < argc; i++) {
		// Avataan tiedosto.
		FILE *fp = fopen(argv[i], "rb");
		// Tulostetaan virhe, jos tiedostoa ei saada auki.
		if (fp == NULL) {
			printf("my-unzip: cannot open file\n");
			exit(1);
		}
		
		int count;
		// Luetaan tiedostosta binääridataa ja tallennetaan se count-muuttujaan.
		while (fread(&count, sizeof(int), 1, fp) == 1) {
			// Poimitaan merkkijonoa vastaava merkki.
			int c = fgetc(fp);
			// Jos tiedoston loppu on saavutettu, poistutaan loopista.
			if (c == EOF) {
				break;
			}
			// Kirjoitetaan merkkiä countin määrittämä määrä.
			for (int j = 0; j < count; j++) {
				putchar(c);
			}
		}
		// Suljetaan tiedosto.
		fclose(fp);
	}
	return 0;
}