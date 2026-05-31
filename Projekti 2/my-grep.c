#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Luodaan grepille oma funktio.
void grep_stream(FILE *stream, const char *searchterm) {
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;
	
	// Luetaan tekstiä, kunnes saavutetaan sen loppu.
	while ((nread = getline(&line, &len, stream)) != -1) {
		// Jos löydetään rivi, joka sisältää hakusanan, tulostetaan rivi.
		if (strstr(line, searchterm) != NULL) {
			printf("%s", line);
		};
	};
	free(line);
};

int main(int argc, char *argv[]) {
	// Tarkistetaan, että käyttäjä antoi hakusanan.
	if (argc < 2) {
		printf("my-grep: searchterm [file ...]\n");
		exit(1);
	};
	
	// Määritetään, että ensimmäinen argumentti (grepin jälkeen) sisältää hakusanan.
	char *searchterm = argv[1];
	
	// Käsitellään kahden argumentin tapaus, jossa hakusanaa etsitään stdin.
	if (argc == 2) {
		grep_stream(stdin, searchterm);
	}
	// Käsitellään tapaus, jossa hakusanaa etsitään tiedosto(i)sta.
	else {
		for (int i = 2; i<argc; i++) {
			// Avataan tiedosto.
			FILE *fp = fopen(argv[i], "r");
			// Tulostetaan virhe, jos tiedostoa ei saada auki.
			if (fp == NULL) {
				printf("my-grep: cannot open file");
				exit(1);
			}
			// Kutsutaan grep_stream-funktiota.
			grep_stream(fp, searchterm);
			// Suljetaan tiedosto.
			fclose(fp);
		}
	}
	
	return 0;
}