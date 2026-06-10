#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
//hedi
//iii
int hashFile(char *source, char *dest)
{
    char command[1000];
    sprintf(command,"sha256sum %s > %s", source, dest);
    return system(command);
}



char* sha256file(char* file)
{
    //creer un fichier tempo
    static char template[] = "/tmp/myfileXXXXXX";
    char fname[1000];
    strcpy(fname, template);
    int fd = mkstemp(fname);
    close(fd);
    
    //calcul hash
    hashFile(file,fname);
    
    //lire hash depuis le fichier tempo
    FILE* f = fopen(fname, "r");
    char* hash = malloc(65 * sizeof(char));
    fgets(hash, 65, f);
    fclose(f);
    
    //supprimer le fichi tempo 
    remove(fname);
    
    return hash;
    
    
}


typedef struct cell 
{
  char *data;
  struct cell *next;
}Cell;

typedef Cell *List;

List* initList(){
   List* L = malloc(sizeof(List));
   *L = NULL;
   return L;
}

Cell* buildCell(char* ch)
{
   Cell* C = malloc(sizeof(Cell));
   C->data=ch;
   C->next=NULL;
   return C;
}

void insertFirst(List *L, Cell* C)
{
   C->next =*L;
   *L = C;
}

char *ctos(Cell *c)
{
    return c->data;
}

char* ltos(List* L)
{
    char* resultat =(char *)malloc(1000 * sizeof(char));
    resultat[0] = '\0';
    Cell* courant = *L;
    
    while(courant !=NULL){
 
       strcat(resultat, ctos(courant));
       if(courant->next != NULL)
       {
          strcat(resultat,"|");
       }
       courant = courant->next;
    }
    return resultat;
}

Cell* listGet(List* L, int i)
{
     Cell* courant= *L;
     int compteur=0;
     while(courant != NULL){
        if(compteur==i){
           return courant;
           }
         compteur++;
         courant = courant->next;
     }
    return NULL;
}

Cell* searchList(List* L, char* str)
{
     Cell* courant= *L;
     while(courant != NULL){
     //voir si ils ont identiques
        if(strcmp(courant->data, str)==0){
           return courant;
           }
         courant = courant->next;
     }
    return NULL;
}
List* stol(char* s)
{
	List* L = initList();
	char* copie = malloc(strlen(s)+1);
	strcpy(copie, s);
	char* token = strtok(copie,"|");
	while (token !=NULL) {
		Cell* c = buildCell(token);
		insertFirst(L,c);
		token = strtok(NULL, "|");
	}	
	return L;
}
void ltof(List* L, char* path) {
	FILE* f = fopen(path,"w");
	char* s = ltos(L);
	fprintf(f, "%s", s);
	fclose(f);
	free(s);
}
List* ftol(char* path) {
	FILE* f = fopen(path,"r");
	char* s = malloc(1000 * sizeof(char));
	fgets(s,1000,f);

	fclose(f);
	List* L = stol(s);
	free(s);
	return(L);
}

List* listdir(char* root_dir)
{
        List* L = initList(); //cration list vide 
        
        DIR* dp= opendir(root_dir); //on ouvre le dossier
        
        //si dossier est vide
        if (dp == NULL){
           return L ;
           }
       struct dirent* ep;//on va pointer sur chaque fichier
       
       while((ep = readdir(dp)) != NULL){
            Cell* c = buildCell(ep->d_name);
            insertFirst(L, c);
            }
       closedir(dp);
       
       return L; //on retourne la liste avec les noms
       
       
}

int file_exists(char* file)
{
       List* L=listdir(".");//on recupere la liste de tt le fichiers 
       
       
       if(searchList(L,file) !=NULL){
           return 1;
       }
       return 0;
}

void cp(char* to, char* from)
{
      
      //ouvrir le fichier source en lecture
      FILE* src = fopen(from,"r");
      
      //ouvrir/creer le fichier destinantion en write
      FILE* dst = fopen(to,"w");
      
      char ligne[1000];
      //lit uneligne de fichier
      while(fgets(ligne,1000,src) !=NULL) {
         fputs(ligne, dst);//ecrire ligne dans destionation
         }
      //fermer les deux fichiers 
      fclose(src);
      fclose(dst);
      
      
}

char* hashToPath(char* hash){
      char* path = (char *)malloc(66*sizeof(char));
      
      path[0]= hash[0];
      path[1]= hash[1];
      
      path[2]= '/';
      
      strcpy(path +3,hash+2);
      
      return path;
}

void blobFile(char* file){
      //calcule le hash de fichier
      char* hash=sha256file(file);
      
      //construire le chemin a partir de hash ab/sd...
      char* path=hashToPath(hash);
      
      char dir[3];
      
      dir[0]= hash[0];
      dir[1]= hash[1];
      
      dir[2]= '\0';
      
      char command[1000];
      sprintf(command,"mkdir -p %s",dir);
      system(command);
      
      sprintf(command,"cp %s %s",file,path);
      system(command);
      
      free(hash);
      free(path);
      }

typedef struct 
{
  char* name;//nom de fichier
  char* hash;//son hash
  int mode;//ses permissions
}WorkFile;

typedef struct 
{
  WorkFile* tab;//tab
  int size;//capacite de tab
  int n;//nb de d=fichiers dedans
}WorkTree;

      void setMode(int mode, char* path){
      char buff [100];
      sprintf(buff,"chmod %d %s",mode,path);
      system(buff);
     }

WorkFile* createWorkFile(char* name){
      WorkFile* wf =(WorkFile *)malloc(sizeof(WorkFile));
      
      wf->name=name;
      
      wf->hash=NULL;
      
      wf->mode=0;
      
      return wf;
      
      }
      
char* wfts(WorkFile* wf){
      char* result =(char *)malloc(350 * sizeof(char));

      sprintf(result,"%s\t%s\t%d",wf->name,wf->hash,wf->mode);
      
      return result;
      
      }
      
WorkFile* stwf(char* ch){
      WorkFile* wf =(WorkFile *)malloc(sizeof(WorkFile));
      
      //strdup = malloc + strcopy
      //strtok decou^pe la chaine
      wf->name=strdup(strtok(ch,"\t"));
      
      wf->hash=strdup(strtok(NULL,"\t"));//avec null continue dans la meme chaine pour te donner le morceau suivant
      
      wf->mode=atoi(strtok(NULL,"\t"));//atoi convertit en int
      
      return wf;
      
      }
WorkTree* initWorkTree(){
      WorkTree* wt =(WorkTree *)malloc(sizeof(WorkTree));
      
      wt->size=10;
      
      wt->n=0;
      
      wt->tab=(WorkFile *)malloc(wt->size* sizeof(WorkFile));
      
      return wt;
      
      }
      
int inWorkTree(WorkTree* wt,char* name){
      
      for(int i=0;i<wt->n;i++){
      if(strcmp(wt->tab[i].name,name) == 0){
         return i;
         }
      }
      
      return -1;
      
      }
int appendWorkTree(WorkTree* wt, char* name, char* hash, int mode)
{
    // 1. Vérifier si le fichier existe déjà
    //    inWorkTree retourne -1 si pas trouvé
    if(inWorkTree(wt, name) != -1)
    {
        return -1;  // déjà présent → on n'ajoute pas
    }

    // 2. Vérifier si le tableau est plein
    if(wt->n >= wt->size)
    {
        return -1;  // tableau plein → on ne peut pas ajouter
    }

    // 3. Ajouter le fichier à la position n
    wt->tab[wt->n].name = name;
    wt->tab[wt->n].hash = hash;
    wt->tab[wt->n].mode = mode;

    // 4. Incrémenter le nombre de fichiers
    wt->n++;

    return 1;  // ajout réussi !
}


 char* wtts(WorkTree* wt)
{
    // 1. Allouer assez de mémoire pour tous les WorkFile
    //    chaque WorkFile → 350 caractères max + '\n'
    char* result = (char* )malloc(wt->n * 350 *sizeof(char));
    result[0] = '\0';  // chaîne vide au départ

    // 2. Parcourir tous les WorkFile
    for(int i = 0; i < wt->n; i++)
    {
        // 3. Convertir le WorkFile en chaîne
        //    avec wfts() qu'on a déjà faite !
        char* ligne = wfts(&wt->tab[i]);

        // 4. Ajouter la ligne au résultat
        strcat(result, ligne);
        strcat(result, "\n");
        free(ligne);
     }

    return result;
}

WorkTree *stwt(char *ch)
{
    // 1. Créer un WorkTree vide
    WorkTree *wt = initWorkTree();

    // 2. Découper la chaîne par '\n' → première ligne
    char *token = strtok(ch, "\n");

    while (token != NULL)
    {
        // 3. Convertir la ligne en WorkFile avec stwf()
        WorkFile *wf = stwf(token);

        // 4. Ajouter le WorkFile dans le WorkTree
        appendWorkTree(wt, wf->name, wf->hash, wf->mode);

        // 5. Ligne suivante
        token = strtok(NULL, "\n");
    }

    return wt;
}

int wttf(WorkTree* wt, char* file)
{
    // 1. Ouvrir le fichier en écriture "w"
    FILE* f = fopen(file, "w");

    // 2. Vérifier que le fichier est bien ouvert
    if(f == NULL)
    {
        return -1;  // erreur !
    }

    // 3. Convertir le WorkTree en chaîne
    //    avec wtts() qu'on a déjà faite !
    char* s = wtts(wt);

    // 4. Écrire la chaîne dans le fichier
    fprintf(f, "%s", s);

    // 5. Fermer le fichier et libérer la mémoire
    fclose(f);
    free(s);

    return 1;  // succès !
}

 WorkTree* ftwt(char* file)
{
    // 1. Ouvrir le fichier
    FILE* f = fopen(file, "r");
    if(f == NULL)
    {
        return NULL;
    }

    // 2. Lire toutes les lignes
    char* s = malloc(1000 * sizeof(char));
    s[0] = '\0';
    char ligne[350];
    while(fgets(ligne, 350, f) != NULL)
    {
        strcat(s, ligne);
    }

    // 3. Fermer le fichier
    fclose(f);

    // 4. Convertir en WorkTree
    WorkTree* wt = stwt(s);

    free(s);
    return wt;
}

char* blobWorkTree(WorkTree* wt)
{
    // 1. Écrire le WorkTree dans un fichier temporaire
    //    avec wttf() qu'on a déjà faite !
    wttf(wt, "tmp.txt");

    // 2. Calculer le hash du fichier temporaire
    //    avec sha256file() du chapitre 1 !
    char* hash = sha256file("tmp.txt");

    // 3. Construire le chemin avec hashToPath()
    //    et ajouter ".t" à la fin
    char* path = hashToPath(hash);

    // 4. Ajouter ".t" à la fin du chemin
    //    ex: "ab/cdef..." → "ab/cdef....t"
    char* pathT = malloc(strlen(path) + 3);
    strcpy(pathT, path);
    strcat(pathT, ".t");

    // 5. Créer le dossier (2 premiers caractères)
    char dir[3];
    dir[0] = hash[0];
    dir[1] = hash[1];
    dir[2] = '\0';

    char cmd[100];
    snprintf(cmd, sizeof(cmd), "mkdir -p %s", dir);
    system(cmd);

    // 6. Copier le fichier temporaire vers le chemin
    cp(pathT, "tmp.txt");

    // 7. Supprimer le fichier temporaire
    remove("tmp.txt");

    free(path);
    free(pathT);

    // 8. Retourner le hash
    return hash;
}




char* saveWorkTree(WorkTree* wt, char* path)
{
    // Parcourir tous les WorkFile du tableau
    for(int i = 0; i < wt->n; i++)
    {
        // Construire le chemin complet du fichier
        // ex: path="." + name="main.c" → "./main.c"
        char fullpath[1000];
        sprintf(fullpath, "%s/%s", path, wt->tab[i].name);

        // Vérifier si c'est un fichier ou un dossier
        struct stat s;
        stat(fullpath, &s);

        if(S_ISREG(s.st_mode))
        {
            // ===== C'est un FICHIER =====

            // 1. Créer le snapshot du fichier
            blobFile(fullpath);

            // 2. Calculer le hash du fichier
            wt->tab[i].hash = sha256file(fullpath);

            // 3. Récupérer les permissions
            wt->tab[i].mode = s.st_mode;
        }
        else if(S_ISDIR(s.st_mode))
        {
            // ===== C'est un DOSSIER =====

            // 1. Lister le contenu du dossier
            List* L = listdir(fullpath);

            // 2. Créer un nouveau WorkTree pour ce dossier
            WorkTree* newWT = initWorkTree();

            // 3. Remplir le nouveau WorkTree avec le contenu
            Cell* cur = *L;
            while(cur != NULL)
            {
                appendWorkTree(newWT, cur->data, NULL, 0);
                cur = cur->next;
            }

            // 4. Appel récursif sur ce dossier
            wt->tab[i].hash = saveWorkTree(newWT, fullpath);

            // 5. Récupérer les permissions du dossier
            wt->tab[i].mode = s.st_mode;
        }
    }

    // Après tout le tableau → sauvegarder le WorkTree
    // et retourner son hash
    return blobWorkTree(wt);
}

 void restoreWorkTree(WorkTree* wt, char* path)
{
    // Parcourir tous les WorkFile
    for(int i = 0; i < wt->n; i++)
    {
        // 1. Construire le chemin du snapshot
        //    hash "abcdef..." → "ab/cdef..."
        char* chemin = hashToPath(wt->tab[i].hash);

        // 2. Construire le chemin de destination
        //    ex: path="." + name="main.c" → "./main.c"
        char dest[1000];
        sprintf(dest, "%s/%s", path, wt->tab[i].name);

        // 3. Est-ce un dossier ? (finit par ".t")
        if(strstr(chemin, ".t") != NULL)
        {
            // ===== C'est un DOSSIER =====

            // 3a. Créer le dossier
            char cmd[2000];
            snprintf(cmd, sizeof(cmd), "mkdir -p %s", dest);
            system(cmd);

            // 3b. Lire le WorkTree depuis le fichier .t
            WorkTree* newWT = ftwt(chemin);

            // 3c. Appel récursif sur ce dossier
            restoreWorkTree(newWT, dest);
        }
        else
        {
            // ===== C'est un FICHIER =====

            // 3a. Copier le snapshot vers la destination
            cp(dest, chemin);

            // 3b. Restaurer les permissions
            chmod(dest, wt->tab[i].mode);
        }

        free(chemin);
    }
}


int main()
{
   printf("========================================\n");
    printf("   CHAPITRE 1 - Hash et SHA256\n");
    printf("========================================\n");
    {
        hashFile("test.txt","hash.txt");
        printf("hashFile : hash.txt cree\n");

        char* hash = sha256file("main.c");
        printf("sha256file : %s\n", hash);
        free(hash);
    }

    printf("========================================\n");
    printf("   CHAPITRE 2 - Liste Chainee\n");
    printf("========================================\n");
    {
        List* L = initList();
        insertFirst(L, buildCell("fichier3.c"));
        insertFirst(L, buildCell("fichier2.c"));
        insertFirst(L, buildCell("fichier1.c"));
        printf("Liste : %s\n", ltos(L));

        Cell* c = listGet(L, 1);
        printf("listGet(1) : %s\n", c->data);

        Cell* found = searchList(L, "fichier2.c");
        printf("searchList : %s\n", found ? found->data : "non trouve");

        List* L2 = stol("a|b|c");
        printf("stol : %s\n", ltos(L2));

        ltof(L, "liste.txt");
        printf("ltof : liste.txt cree\n");

        List* L3 = ftol("liste.txt");
        printf("ftol : %s\n", ltos(L3));
    }

    printf("========================================\n");
    printf("   CHAPITRE 3 - Gestion Fichiers Git\n");
    printf("========================================\n");
    {
        printf("listdir(.) :\n");
        List* L = listdir(".");
        Cell* cur = *L;
        while(cur != NULL){
            printf("  %s\n", cur->data);
            cur = cur->next;
        }

        printf("file_exists(main.c) : %d\n", file_exists("main.c"));
        printf("file_exists(toto.c) : %d\n", file_exists("toto.c"));

        cp("copie.c", "main.c");
        printf("cp : copie effectuee\n");

        char* path = hashToPath("abcdef1234567890abcdef1234567890abcdef1234567890abcdef1234567890");
        printf("hashToPath : %s\n", path);
        free(path);

        blobFile("main.c");
        printf("blobFile : snapshot cree\n");
    }

    printf("========================================\n");
    printf("   CHAPITRE 4 - WorkFile et WorkTree\n");
    printf("========================================\n");
    {
        // createWorkFile
        WorkFile* wf = createWorkFile("main.c");
        printf("createWorkFile : name=%s hash=%s mode=%d\n",
               wf->name,
               wf->hash ? wf->hash : "NULL",
               wf->mode);

        // wfts
        wf->hash = "ab/cdef1234567890";
        wf->mode = 644;
        char* wfStr = wfts(wf);
        printf("wfts : %s\n", wfStr);

        // stwf
        WorkFile* wf2 = stwf(wfStr);
        printf("stwf : name=%s hash=%s mode=%d\n",
               wf2->name, wf2->hash, wf2->mode);

        // initWorkTree
        WorkTree* wt = initWorkTree();
        printf("initWorkTree : size=%d n=%d\n", wt->size, wt->n);

        // appendWorkTree
        printf("appendWorkTree(main.c)   : %d\n",
               appendWorkTree(wt, "main.c",   "ab/cdef...", 644));
        printf("appendWorkTree(makefile) : %d\n",
               appendWorkTree(wt, "makefile", "ef/ghij...", 644));
        printf("appendWorkTree(test.txt) : %d\n",
               appendWorkTree(wt, "test.txt", "ij/klmn...", 644));
        printf("appendWorkTree(main.c) doublon : %d\n",
               appendWorkTree(wt, "main.c",   "ab/cdef...", 644));
        printf("n = %d\n", wt->n);

        // inWorkTree
        printf("inWorkTree(makefile) : %d\n", inWorkTree(wt, "makefile"));
        printf("inWorkTree(toto.c)   : %d\n", inWorkTree(wt, "toto.c"));

        // wtts
        char* wtStr = wtts(wt);
        printf("wtts :\n%s\n", wtStr);

        // stwt
        WorkTree* wt2 = stwt(wtStr);
        printf("stwt : n=%d\n", wt2->n);

        // wttf
        printf("wttf : %d\n", wttf(wt, "worktree.txt"));

        // ftwt
        WorkTree* wt3 = ftwt("worktree.txt");
        printf("ftwt : n=%d\n", wt3->n);

        // blobWorkTree
        WorkTree* wt4 = initWorkTree();
        appendWorkTree(wt4, "main.c",   "ab/cdef...", 644);
        appendWorkTree(wt4, "makefile", "ef/ghij...", 644);
        char* blobHash = blobWorkTree(wt4);
        printf("blobWorkTree : %s\n", blobHash);
        printf("dossier : %c%c/\n", blobHash[0], blobHash[1]);
        free(blobHash);
    }

  printf("========================================\n");
printf("   CHAPITRE 5 - Sauvegarde/Restauration\n");
printf("========================================\n");
{
    // Créer manuellement le WorkTree
    // avec SEULEMENT les fichiers du projet
    WorkTree* wt5 = initWorkTree();
    appendWorkTree(wt5, "main.c",   NULL, 0);
    appendWorkTree(wt5, "makefile", NULL, 0);
    appendWorkTree(wt5, "test.txt", NULL, 0);
    printf("WorkTree créé avec %d fichiers\n", wt5->n);

    // Sauvegarder
    printf("saveWorkTree en cours...\n");
    char* saveHash = saveWorkTree(wt5, ".");
    printf("saveWorkTree hash : %.10s...\n", saveHash);

    // Afficher
    for(int i = 0; i < wt5->n; i++){
        printf("  name=%-15s hash=%.10s... mode=%d\n",
               wt5->tab[i].name,
               wt5->tab[i].hash ? wt5->tab[i].hash : "NULL",
               wt5->tab[i].mode);
    }

    // Restaurer
    printf("restoreWorkTree en cours...\n");
    system("mkdir -p ./restore_test");
    restoreWorkTree(wt5, "./restore_test");
    printf("Restauration terminée\n");
    system("ls -la ./restore_test");

    free(saveHash);
   

    // Vérifie dans le terminal :
    // ls ab/    → tu verras un fichier ".t"
    //free(s2);
    
}
  return 0;
}


