/*10. Napisati program koji čita datoteku drzave.txt u kojoj su zapisani nazivi pojedinih država. Uz
ime države u datoteci se nalazi i ime dodatne datoteke u kojoj se nalaze gradovi pojedine
države. Svaka datoteka koja predstavlja državu sadrži popis gradova u formatu naziv_grada,
broj_stanovnika.
a) Potrebno je formirati sortiranu vezanu listu država po nazivu. Svaki čvor vezane liste
sadrži stablo gradova sortirano po broju stanovnika, zatim po nazivu grada.
b) Potrebno je formirati stablo država sortirano po nazivu. Svaki čvor stabla sadrži vezanu
listu gradova sortiranu po broju stanovnika, zatim po nazivu grada.
Nakon formiranja podataka potrebno je ispisati države i gradove te omogućiti korisniku putem
tastature pretragu gradova određene države koji imaju broj stanovnika veći od unosa na
tastaturi.*/

#define _CRT_SECURE_NO_WARNINGS

#define MAX_BUFFER 1024

#define ARG_ERR -1
#define MEM_ALLOC_ERR -2
#define FILE_ERR -3

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


struct _bTree;
typedef struct _bTree* posTree;

struct _List;
typedef struct _List* posList;

typedef struct _bTree 
{
	char* name;
	int population;
	posList list;
	posTree left;
	posTree right;
}bTree;

typedef struct _List
{
	char* name;
	int population;
	posTree tree;
	posList next;
}List;


int printMenu(char** menuList, int size);
int menuChoice(int size);
int menu(posList head, posTree root);
int getNumChoice();
int simpleQuestionAction(char* question);

int makeA(char* filename, posList head);
posTree makeB(char* filename);
posTree readCityA(char* filename);
int readCityB(char* filename, posList head);

posList makeEmptyList();
posTree makeEmptyTree();
posList makeNewListElement(int population, char* name);
posTree makeNewTreeElement(int population, char* name);

char* allocName(char* name);
int addList(posList head, posList new);
int sortInputListA(posList head, posList new);
int sortInputListB(posList head, posList new);
posTree addByNameTreeA(posTree root, char* name, int population);
posTree addByNameTreeB(posTree root, char* name, posList head);
int formatString(char* string);

int search(posList head);
posTree searchHead(posList head, char* input);
int printCountries(posList head);
int printA(posList head);
int printB(posTree root);
int printCityTree(posTree root);
int printCityList(posList head);
int printAbove(posTree root, int value);
int printUnder(posTree root, int value);

int freeTree(posTree root);
int freeList(posList head);
int callError(int code, char* location);

int main()
{
	posList head = makeEmptyList();
	if (head == NULL) return MEM_ALLOC_ERR;

	int status = 0;

	if ((status = makeA("drzave.txt", head)) < 0)
	{
		freeList(head);
		return callError(status, "makeA");
	}

	posTree root = makeB("drzave.txt");
	if(root == NULL)
	{
		freeList(head);
		return callError(FILE_ERR, "makeB");
	}

	printf("Zadatak 10");
	status = menu(head, root);
	
	freeList(head);
	freeTree(root);

	return callError(status, "menu");
}

// Ispisuje clanove menija i red
int printMenu(char** menuList, int size)
{
	printf("\n--------------------\n");
	for (int i = 0; i < (size); i++)printf("%d. %s\n", i + 1, menuList[i]);
	printf("0. Izlaz\n");
	printf("--------------------\n: ");

	return 0;
}

// Jednostavni birac broja
int menuChoice(int size)
{
	if (size <= 0) return 0;
	char buffer[MAX_BUFFER] = { 0 };
	int choice = 0;

	while (1)
	{
		fgets(buffer, MAX_BUFFER, stdin);
		if ((sscanf(buffer, "%d", &choice) == 1) && choice >= 0 && choice < size + 1) break;
		printf("Unesite broj unutar indeksa!: ");
	}
	return choice;
}

// UI
int menu(posList head, posTree root)
{
	char* menuList[] = { "Ispis A", "Ispis B", "Pretrazi" };
	int size = (int)sizeof(menuList) / (int)sizeof(menuList[0]);;

	printMenu(menuList, size);
	int choice = menuChoice(size), status = 0;

	

	switch (choice)
	{
	case 1:
		status = printA(head);
		break;
	case 2:
		printf("\nB\n");
		status = printB(root);
		break;
	case 3:
		status = search(head);
		break;
	default:
		return 0;
	}
	if (status == 0) status = menu(head, root);
	return status;
}

// Unos broja
int getNumChoice()
{
	char buffer[MAX_BUFFER] = { 0 };
	int choice = 0;

	fgets(buffer, MAX_BUFFER, stdin);
	while (sscanf(buffer, "%d", &choice) != 1 || choice <= 0)
	{
		printf("Upisite broj:\n");
		fgets(buffer, MAX_BUFFER, stdin);
	}
	return choice;
}

// Jednostavna pitalica za d/n tip pitanja
int simpleQuestionAction(char* question)
{
	if (question == NULL) return ARG_ERR;

	char buffer[MAX_BUFFER] = { 0 };
	char doAction = '\0';
	while (1)
	{
		printf("%s", question);
		if (fgets(buffer, MAX_BUFFER, stdin) == NULL) return ARG_ERR;

		if (sscanf(buffer, " %c", &doAction) == 1)
		{
			if (doAction == 'p' || doAction == 'P') return 500;
			else if (doAction == 'I' || doAction == 'i') return 0;
		}
	}
	return 0;
}

// Izradivac onog zadanog u A
int makeA(char* filename, posList head)
{
	if (filename == NULL || head == NULL) return ARG_ERR;

	char buffer[MAX_BUFFER] = { 0 };
	char name[MAX_BUFFER] = { 0 };
	char cFilename[MAX_BUFFER] = { 0 };

	FILE* file = fopen(filename, "r");
	if (file == NULL) return FILE_ERR;
	posList new = NULL;

	while (fgets(buffer, MAX_BUFFER, file) != NULL)
	{
		if (sscanf(buffer, " %s %s", name, cFilename) == 2)
		{
			formatString(name);
			new = makeNewListElement(0, name);

			if (new == NULL)
			{
				fclose(file);
				return MEM_ALLOC_ERR;
			}

			new->tree = readCityA(cFilename);

			if (new->tree == NULL)
			{
				free(new->name);
				free(new);

				fclose(file);
				return FILE_ERR;
			}

			sortInputListA(head, new);
		}
	}
	fclose(file);
	return 0;
}

// Izradivac onog zadanog u B
posTree makeB(char* filename)
{
	if (filename == NULL) return NULL;

	char buffer[MAX_BUFFER] = { 0 };
	char name[MAX_BUFFER] = { 0 };
	char cFilename[MAX_BUFFER] = { 0 };

	posTree root = NULL;

	FILE* file = fopen(filename, "r");
	if (file == NULL) return NULL;
	

	while (fgets(buffer, MAX_BUFFER, file) != NULL)
	{
		if (sscanf(buffer, " %s %s", name, cFilename) == 2)
		{
			posList head = makeEmptyList();
			if(head == NULL || readCityB(cFilename, head) < 0)
			{
				freeList(head);
				freeTree(root);
				fclose(file);
				return NULL;
			}
			

			formatString(name);

			root = addByNameTreeB(root, name, head);
		}
	}
	fclose(file);
	return root;
}

// Cita gradove u drzavi i radi stablo
posTree readCityA(char* filename)
{
	if (filename == NULL) return NULL;

	char buffer[MAX_BUFFER] = { 0 };
	char name[MAX_BUFFER] = { 0 };
	int population = 0;

	FILE* file = fopen(filename, "r");

	if (file == NULL) return NULL;

	posTree temp = NULL;


	while (fgets(buffer, MAX_BUFFER, file) != NULL)
	{
		if ((sscanf(buffer, " %[^,],%d", name, &population)) == 2)
		{
			formatString(name);
			posTree tempErrCheck = addByNameTreeA(temp, name, population);
			if (tempErrCheck == NULL)
			{
				freeTree(temp);
				fclose(file);
				return NULL;
			}
			temp = tempErrCheck;
		}
	}

	fclose(file);
	return temp;
}

// Cita gradove u drzavi i radi listu
int readCityB(char* filename, posList head)
{
	if (filename == NULL || head == NULL) return ARG_ERR;

	char buffer[MAX_BUFFER] = { 0 };
	char name[MAX_BUFFER] = { 0 };
	int population = 0;

	FILE* file = fopen(filename, "r");

	if (file == NULL) return FILE_ERR;


	while (fgets(buffer, MAX_BUFFER, file) != NULL)
	{
		if ((sscanf(buffer, " %[^,],%d", name, &population)) == 2) 
		{
			formatString(name);
			posList newElement = makeNewListElement(population, name);

			if(newElement == NULL)
			{
				fclose(file);
				return MEM_ALLOC_ERR;
			}

			sortInputListB(head, newElement);
		}

		
	}
	fclose(file);
	return 0;
}

// Stvara prazni element vezane liste
posList makeEmptyList()
{
	posList temp = (posList)malloc(sizeof(List));

	if (temp == NULL) return NULL;

	temp->name = NULL;
	temp->population = 0;
	temp->tree = NULL;
	temp->next = NULL;

	return temp;
}

// Stvara prazni element stabla
posTree makeEmptyTree()
{
	posTree temp = (posTree)malloc(sizeof(bTree));

	if (temp == NULL) return NULL;

	temp->left = NULL;
	temp->population = 0;
	temp->list = NULL;
	temp->name = NULL;
	temp->right = NULL;

	return temp;
}

// Stvara element liste
posList makeNewListElement(int population, char* name)
{
	posList temp = makeEmptyList();
	if (temp == NULL) return NULL;

	if (population > 0) temp->population = population;

	char* nameTemp = allocName(name);

	if (nameTemp == NULL)
	{
		free(temp);
		return NULL;
	}

	temp->name = nameTemp;

	return temp;

}

// Stvara element stabla
posTree makeNewTreeElement(int population, char* name)
{
	posTree temp = makeEmptyTree();
	if (temp == NULL) return NULL;

	if (population > 0) temp->population = population;

	char* nameTemp = allocName(name);

	if (nameTemp == NULL)
	{
		free(temp);
		return NULL;
	}

	temp->name = nameTemp;

	return temp;

}

// Alocira memoriju za ime
char* allocName(char* name)
{

	char* temp = (char*)malloc(strlen(name) + 1);
	if (temp == NULL) return NULL;

	strcpy(temp, name);
	return temp;
}

// Dodaje element iza onog u head
int addList(posList head, posList new)
{
	if (head == NULL || new == NULL) return ARG_ERR;

	new->next = head->next;
	head->next = new;

	return 0;
}

// dodaje element u listu (B)
int sortInputListB(posList head, posList new)
{
	if (head == NULL || new == NULL) return ARG_ERR;

	posList temp = head;

	while (temp->next != NULL && (temp->next->population < new->population || (temp->next->population == new->population && strcmp(temp->next->name, new->name) < 0))) temp = temp->next;

	addList(temp, new);

	return 0;
}

// dodaje element u listu (A)
int sortInputListA(posList head, posList new)
{
	if (head == NULL || new == NULL) return ARG_ERR;

	posList temp = head;
	int compare = 0;

	while (temp->next != NULL && (compare = strcmp(temp->next->name, new->name)) <= 0)
	{
		if (compare == 0)
		{
			freeTree(new->tree);
			free(new->name);
			free(new);
			return 0;
		}

		temp = temp->next;
	}


	addList(temp, new);

	return 0;
}

// Dodaje element u stablo (B)
posTree addByNameTreeB(posTree root, char* name, posList head)
{
	if (root == NULL)
	{
		posTree temp = makeNewTreeElement(0, name);
		if (temp == NULL)
		{
			freeList(head);
			return NULL;
		}
		temp->list = head;
		return temp;
	}

	int compare = strcmp(root->name, name);

	if (compare < 0) root->right = addByNameTreeB(root->right, name, head);
	else if (compare > 0) root->left = addByNameTreeB(root->left, name, head);
	else freeList(head);

	return root;
}

// Dodaje element u stablo (A)
posTree addByNameTreeA(posTree root, char* name, int population)
{
	if (root == NULL) return makeNewTreeElement(population, name);


	if (root->population > population) root->left = addByNameTreeA(root->left, name, population);
	else if (root->population < population) root->right = addByNameTreeA(root->right, name, population);

	else
	{
		int compare = strcmp(root->name, name);

		if (compare < 0) root->right = addByNameTreeA(root->right, name, population);
		else if (compare > 0) root->left = addByNameTreeA(root->left, name, population);
	}
	return root;
}

// Formatira string da samo pocetno slovo bude veliko sva druga mala
int formatString(char* string)
{
	if (string == NULL) return ARG_ERR;
	if (string[0] == '\0') return 0;

	string[0] = toupper(string[0]);
	for (int i = 1; string[i] != '\0'; i++) string[i] = tolower(string[i]);

	return 0;
}

// Pretrazuje preko A gradove u odredenoj drzave s obzirom na trazeni broj stanovnika
int search(posList head)
{
	char buffer[MAX_BUFFER] = { 0 };
	char input[MAX_BUFFER] = { 0 };
	posTree choiceTree = NULL;


	printCountries(head);

	while (1)
	{

		printf("\nNapisite koju drzavu trazite?\n");
		fgets(buffer, MAX_BUFFER, stdin);
		if (sscanf(buffer, " %[^\n]", input) == 1)
		{
			formatString(input);

			choiceTree = searchHead(head, input);

			if (choiceTree != NULL) break;
		}
		printf("Drzava nije u listi!\n");
		printCountries(head);
	}

	printf("Upsite limit!\n");
	int choice = getNumChoice();

	int printChoice = simpleQuestionAction("Unesite p/P za prikaz stanovnika preko, ili i/I za ispod\n\n");

	if (printChoice == 0) printUnder(choiceTree, choice);
	else if (printChoice == 500) printAbove(choiceTree, choice);

	return 0;
}

// Vraca root u listi
posTree searchHead(posList head, char* input)
{
	if (head == NULL || input == NULL) return NULL;

	posList temp = head->next;
	formatString(input);

	while (temp != NULL)
	{
		if (strcmp(temp->name, input) == 0) break;
		temp = temp->next;
	}
	return ((temp != NULL) ? temp->tree : NULL);
}

// Ispisuje drzave
int printCountries(posList head)
{
	if (head == NULL) return ARG_ERR;
	printf("Sve drzave!:\n");
	posList temp = head->next;
	while (temp != NULL)
	{
		printf("%s\n", temp->name);
		temp = temp->next;
	}
	return 0;
}

// Ispisuje A
int printA(posList head)
{
	if (head == NULL) return ARG_ERR;
	posList temp = head->next;
	printf("\nA \n");
	while (temp != NULL)
	{
		printf("%s: \n", temp->name);
		printCityTree(temp->tree);
		temp = temp->next;
	}
	return 0;
}

// Ispisuje B
int printB(posTree root)
{
	if (root == NULL) return 0;
	printB(root->left);
	printf("%s: \n", root->name);
	printCityList(root->list);
	printB(root->right);

	return 0;

}

// Ispisuje stablo gradova
int printCityTree(posTree root)
{
	if (root == NULL) return 0;

	printCityTree(root->left);
	printf("\t%s :%d\n", root->name, root->population);
	printCityTree(root->right);

	return 0;
}

// Ispisuje listu gradova
int printCityList(posList head)
{
	if (head == NULL) return ARG_ERR;
	posList temp = head->next;
	while(temp != NULL)
	{
		printf("\t%s : %d\n", temp->name, temp->population);
		temp = temp->next;
	}
	return 0;
}

// Ispisuje kod pretrazivanja za iznad nekog broja stanovnika
int printAbove(posTree root, int value)
{
	if (root == NULL) return 0;

	if (root->population > value)
	{
		printAbove(root->left, value);
		printf("|%s : %d|\n", root->name, root->population);
	}

	printAbove(root->right, value);

	return 0;
} 

// Ispisuje za ispod nekog broja stanovnika
int printUnder(posTree root, int value)
{
	if (root == NULL) return 0;

	printUnder(root->left, value);

	if (root->population < value)
	{
		printf("|%s : %d|\n", root->name, root->population);
		printUnder(root->right, value);
	}
	return 0;
}

// Ispisuje odgovorajucu gresku i vraca istu
int callError(int code, char* location)
{
	switch (code)
	{
	case FILE_ERR:
		printf("Greska pri otvaranju filea! (%s)\n", location);
		return FILE_ERR;
	case ARG_ERR:
		printf("Greska s argumentima! (%s)\n", location);
		return ARG_ERR;
	case MEM_ALLOC_ERR:
		printf("Greska pri alokaciji memorije! (%s)\n", location);
		return MEM_ALLOC_ERR;
	default:
		return 0;
	}
}

// Cisti stablo
int freeTree(posTree root)
{
	if (root == NULL) return 0;

	freeTree(root->left);
	freeTree(root->right);

	if (root->list != NULL) freeList(root->list);
	free(root->name);
	free(root);

	return 0;
}

// Cisti listu
int freeList(posList head)
{
	posList temp = NULL;
	posList clear = head;
	while (clear != NULL)
	{
		temp = clear->next;
		free(clear->name);
		if (clear->tree != NULL) freeTree(clear->tree);
		free(clear);
		clear = temp;
	}
	return 0;
}