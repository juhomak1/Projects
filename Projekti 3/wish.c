#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

// Luodaan funktio, joka tulostaa virheilmoituksen.
void print_error() {
	char error_message[30] = "An error has occurred\n";
	write(STDERR_FILENO, error_message, strlen(error_message));
}


int main(int argc, char *argv[]) {
	char *input = NULL;
	size_t buffer = 0;
	ssize_t characters;
	char *args[65];
	int i;
	char *shell_paths[64];
	int batch_mode = 0;
	FILE *source = stdin;
	
	// Alustetaan taulukko, joka sisältää komentojen polut.
	shell_paths[0] = "/bin";
	for (int x=1; x<64; x++) {
		shell_paths[x] = NULL;
	}
	
	// Tarkistetaan, haluaako käyttäjä batch-tilan.
	if (argc == 2) {
		source = fopen(argv[1], "r");
		batch_mode = 1;
		if (source == NULL) {
			print_error();
			exit(1);
		}
	}
	
	// Tarkistetaan, ettei argumentteja ole liikaa.
	if (argc > 2) {
		print_error();
		exit(1);
	}
	
	while(1) {
	
		// Tulostetaan prompt.
		if (batch_mode == 0) {
			printf("wish>");
		}
	
		// Tallennetaan käyttäjän syöte muistiin.
		characters = getline(&input, &buffer, source);
		
		// Tarkistetaan, ollaanko saavutettu syötteen loppu.
		if (characters == -1) {
			break;
		}
		
		// Poistetaan turha rivinvaihto käyttäjän syötteen lopusta.
		input[strcspn(input, "\n")] = '\0';
		
		// Luodaan taulukko lapsiprosessien id:ille.
		pid_t child_pids[64];
		int child_count = 0;
		// Luodaan pointteri strtok_r-komentoja varten.
		char *saveptr1;
		
		// Pilkotaan syöte &-merkkien kohdalta.
		char *command = strtok_r(input, "&", &saveptr1);
		
		while (command != NULL) {
			
			// Redirection on oletuksena pois käytöstä.
			int redirection = 0;
			// Luodaan pointteri siltä varalta, että syötteessä on >.
			char *redir_ptr = strchr(command, '>');
			// Luodaan muuttuja tulostetiedostolle redirectionin varalle.
			char *output_file = NULL;
			// Luodaan pointterit strtok_r-komentoja varten.
			char *saveptr2;
			char *saveptr_file;
			
			// Tarkistetaan, onko syötteessä >.
			if (redir_ptr != NULL) {
				redirection = 1;
				
				// Katkaistaan syöte >-merkin kohdalta.
				*redir_ptr = '\0';
				// Määritetään >-jälkeinen osa tulostetiedostoksi ja siistitään mahdolliset välilyönnit pois.
				output_file = redir_ptr + 1;
				output_file = strtok_r(output_file, " \t", &saveptr_file);
				
				// Tarkistetaan, että tiedoston nimi on annettu ja että mitään ylimääräistä ei annettu.
				if (output_file == NULL || strtok_r(NULL, " \t", &saveptr_file) != NULL) {
					print_error();
					command = strtok_r(NULL, "&", &saveptr1);
					continue;
				}
			}
			
			// Alustetaan args[].
			for (int x=0; x<65; x++) {
				args[x] = NULL;
			}
			
			args[0] = strtok_r(command, " \t", &saveptr2);
			
			// Palataan takaisin silmukan alkuun, jos käyttäjä ei syöttänyt mitään.
			if (args[0] == NULL) {
				command = strtok_r(NULL, "&", &saveptr1);
				continue;
			}
			
			// Pilkotaan komento välilyöntien ja tabulaattoreiden kohdalta.
			for (i=1; i<64; i++) {
				args[i] = strtok_r(NULL, " \t", &saveptr2);
				if (args[i] == NULL) {
					break;
				}
			}
			args[i] = NULL;
			
			// Tarkistetaan, haluaako käyttäjä poistua.
			if (strcmp(args[0], "exit") == 0) {
				if (args[1] != NULL) {
					print_error();
					command = strtok_r(NULL, "&", &saveptr1);
					continue;
				}
				if (source != stdin) {
					fclose(source);
				}
				free(input);
				exit(0);
			}
			
			// Käsitellään tapaus, jossa käyttäjän antama komento oli cd.
			if (strcmp(args[0], "cd") == 0) {
				if (args[1] == NULL || args[2] != NULL) {
					print_error();
				}
				else if (chdir(args[1]) != 0) {
					print_error();
				}
				command = strtok_r(NULL, "&", &saveptr1);
				continue;
			}
			
			// Käsitellään tapaus, jossa käyttäjän antama komento oli path.
			if (strcmp(args[0], "path") == 0) {
				for (int p=0; p<64; p++) {
					shell_paths[p] = NULL;
				}
				for (int a=1; a<64; a++) {
					if (args[a] == NULL) {
						break;
					}
					shell_paths[a-1] = args[a];
				}
				command = strtok_r(NULL, "&", &saveptr1);
				continue;
			}
			
		
		
			char full_path[256];
			int found = 0;
			for (int j=0; j<64; j++) {
				// Jos shell_paths-taulukon loppu on saavutettu (kaikki loput arvot NULL), poistutaan silmukasta
				if (shell_paths[j] == NULL) {
					break;
				}
				// Muodostetaan käyttäjän antaman komennon polku.
				sprintf(full_path, "%s/%s", shell_paths[j], args[0]);
				
				// Tarkistetaan, löytyykö käyttäjän antama komento.
				if (access(full_path, X_OK) == 0) {
					args[0] = full_path;
					found = 1;
					break;
				}
			}
			// Jos komentoa ei löytynyt, tulostetaan virhe ja palataan silmukan alkuun.
			if (found == 0) {
				print_error();
				command = strtok_r(NULL, "&", &saveptr1);
				continue;
			}
			
			// Luodaan lapsiprosessi ja ajetaan sillä käyttäjän antama komento.
			pid_t pid = fork();
			if (pid == 0) {
				// Ohjataan tuloste tiedostoon, jos redirection on käytössä.
				if (redirection) {
					int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
					
					if (fd < 0) {
						print_error();
						exit(1);
					}
					close(STDOUT_FILENO);
					dup(fd);
					close(STDERR_FILENO);
					dup(fd);
					
					close(fd);
				}
				
				// Ajetaan komennot ja tulostetaan virhe, mikäli execv ei sulje lapsiprosessia.
				execv(args[0], args);
				print_error();
				exit(1);
			}
			else {
				// Tallennetaan lapsien id:t muistiin
				child_pids[child_count] = pid;
				
				child_count++;
			}
			command = strtok_r(NULL, "&", &saveptr1);
		}
		// Emoprosessi odottaa, kunnes lapsiprosessit ovat valmiita.
		for (int c=0; c<child_count; c++) {
			waitpid(child_pids[c], NULL, 0);
		}
	}
	// Suljetaan tiedosto.
	if (source != stdin) {
		fclose(source);
	}
	
	// Vapautetaan muisti.
	free(input);
	
	return 0;
}