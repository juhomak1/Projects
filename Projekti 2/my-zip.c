#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	// Tarkistetaan, että käyttäjä antoi vähintään yhden zipattavan tiedoston.
	if (argc < 2) {
		printf("my-zip: file1 [file2 ...]\n");
		exit(1);
	};
	
	// Luodaan muuttujat current, joka pitää käsiteltävää merkkiä, previous, joka pitää edellistä merkkiä, ja count, joka laskee peräkkäisten samojen merkkien määrän.
	int current;
	int previous = EOF;
	int count = 0;
	
	for (int i=1; i < argc; i++) {
		// Avataan tiedosto.
		FILE *fp = fopen(argv[i], "r");
		// Tulostetaan virhe, jos tiedostoa ei saada auki.
		if (fp == NULL) {
			printf("my-zip: cannot open file\n");
			exit(1);
		}
		
		// Silmukka pyörii kunnes current on tiedoston lopussa.
		while ((current = fgetc(fp)) != EOF) {
			// Käsitellään alkutilanne, jossa previous on asetettu tiedoston loppuun.
			if (previous == EOF) {
				previous = current;
				// Ensimmäinen merkki muodostaa samojen merkkien jonon, jonka pituus on 1.
				count = 1;
			}
			// Käsitellään tilanne, jossa käsiteltävä merkki on sama kuin edellinen.
			else if (current == previous) {
				// Kasvatetaan samojen merkkien jonon pituutta yhdellä.
				count++;
			}
			// Käsitellään tilanne, jossa käsiteltävä merkki on eri kuin edellinen.
			else {
				// Tulostaa count-muuttujan arvon binääridatana.
				fwrite(&count, sizeof(int), 1, stdout);
				// Tulostaa edellisen merkin.
				fputc(previous, stdout);
				// Vaihdetaan previous viittaamaan uuteen merkkiin.
				previous = current;
				// Palautetaan jonon pituuslaskuri yhteen.
				count = 1;
			}
		}
		// Suljetaan tiedosto.
		fclose(fp);
	}
	
	// Lopussa tulostetaan vielä viimeinen merkkijono, koska sitä ei vielä käsitelty silmukassa.
	if (count > 0) {
		fwrite(&count, sizeof(int), 1, stdout);
		fputc(previous, stdout);
	}
	return 0;
}