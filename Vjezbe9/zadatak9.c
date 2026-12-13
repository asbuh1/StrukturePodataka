/*9. Zadan je niz brojeva 2, 5, 7, 8, 11, 1, 4, 2, 3, 7 koji su spremljeni u čvorove binarnog stabla.
a) Napisati funkciju insert koja dodaje element u stablo tako da se pozivima te funkcije za
sve element zadanog niza brojeva stvori stablo kao na slici Slika 1. Funkcije vraća
pokazivač na korijen stabla.
b) Napisati funkciju replace koja će svaki element stabla zamijeniti sumom elemenata u
njegovom lijevom i desnom podstablu (tj. sumom svih potomaka prije zamjene
vrijednosti u tim potomcima). Npr. stablo sa slike Slika 1 transformirat će se u stablo na
slici Slika 2.
c) Prepraviti program na način da umjesto predefiniranog cjelobrojnog polja korištenjem
funkcije rand() generira slučajne brojeve u rasponu <10, 90>. Također, potrebno je
upisati u datoteku sve brojeve u inorder prolasku nakon korištenja funkcije iz a), zatim b)
dijela zadatka.*/


#define _CRT_SECURE_NO_WARNINGS

#define ARG_ERR -1
#define MEM_ALLOC_ERR -2
#define FILE_ERR -3

#define MAX_BUFFER 1024

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>



struct _bTree;
typedef struct _bTree* Position;
typedef struct _bTree
{
	int value;
	Position left;
	Position right;
}bTree;

Position newEmpty();
Position make(int val);
Position insert(int val, Position root);
int replace(Position root);
int generator(Position* root, int size);
int getNumChoice();
int inOrderToFile(Position root, char* mode, char* filename, int size);
int* inOrderArr(Position root, int size);
int inOrder(Position root, int* file, int* i);
int run(int size, char* filename);
int filePrint(int size, int num);
int freeAll(Position root);
int callError(int code, char* location);


int main()
{
	srand((unsigned)time(NULL));

	printf("Koliko stabla zelite?:\n");
	int choiceN = getNumChoice();

	printf("Koliko duga zelite da budu?:\n");
	int choiceLength = getNumChoice();

	return filePrint(choiceLength, choiceN);
}

// Stvara prazni cvor
Position newEmpty()
{
	Position temp = (Position)malloc(sizeof(bTree));
	if (temp == NULL) return NULL;
	temp->left = NULL;
	temp->right = NULL;
	temp->value = 0;

	return temp;
}

// Stvara cvor sa vrijednosti
Position make(int val)
{
	Position temp = newEmpty();
	if (temp == NULL) return NULL;
	temp->value = val;
	return temp;
}

// Umece cvor u  stablo prema slici 1
Position insert(int val, Position root)
{
	if (root == NULL) return make(val);

	if (val > root->value) root->left = insert(val, root->left);
	else root->right = insert(val, root->right);

	return root;
}

// Pretvara stablo iz slike 1 u sliku 2
int replace(Position root)
{
	if (root == NULL) return 0;

	int temp = root->value;

	root->value = replace(root->left) + replace(root->right);

	return root->value + temp;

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

// Generira size nasumicnih brojeva od 10 do 90 i ubacuje ih u stablo
int generator(Position* root, int size)
{
	if (size <= 0) return ARG_ERR;

	for(int i = 0 ; i < size;i++)
	{
		int random = rand() % 81 + 10;
		Position temp = insert(random, *root);
		if (temp == NULL)
		{
			freeAll(*root);
			return MEM_ALLOC_ERR;
		}

		*root = temp;
	}

	return 0;
}

// Stavlja stablo u file
int inOrderToFile(Position root, char * mode, char* filename, int size)
{
	if (root == NULL || mode == NULL || filename == NULL || size <= 0) return ARG_ERR;

	FILE* file = fopen(filename, mode);

	if (file == NULL) return FILE_ERR;

	int* toFile = inOrderArr(root, size);

	if (toFile == NULL)
	{
		fclose(file);
		return MEM_ALLOC_ERR;
	}
	
	for(int i = 0; i < size ; i ++)
	{
		fprintf(file, "%d\n", toFile[i]);
	}
	fprintf(file, "\n");
	free(toFile);
	fclose(file);

	return 0;
}

// Vraca niz inorder vrijednosti stabla
int* inOrderArr(Position root, int size)
{
	if (root == NULL || size <= 0) return NULL;

	int* toFile = (int*)malloc(sizeof(int) * size);

	if (toFile == NULL) return NULL;

	int i = 0;
	inOrder(root, toFile, &i);

	return toFile;
}

// Sam inorder
int inOrder(Position root, int* toFile, int*  i)
{
	if (root == NULL || toFile == NULL) return 0;

	inOrder(root->left, toFile, i);
	toFile[(*i)++] = root->value;
	inOrder(root->right, toFile, i);
	
	return 0;
}

// Generira n kolicinu nasumicnih stabala size duzine
int filePrint(int size, int num)
{
	if (num <= 0 || size <= 0) return ARG_ERR;

	char filename[MAX_BUFFER] = { 0 };
	
	int status = 0;
	printf("GENERIRANO:\n");
	for(int i = 0; i < num; i++)
	{
		snprintf(filename, MAX_BUFFER, "stablo%d.txt", i+1);
		printf("%s\n", filename);
		if ((status = run(size, filename)) < 0) return status;
	}

	return 0;

}

// Pokrece nastajanje 1 stabla
int run(int size, char* filename)
{
	if (size <= 0 || filename == NULL) return ARG_ERR;

	int status = 0;

	Position root = NULL;
	if ((status = generator(&root, size)) < 0) return callError(status, "generator");
	if ((status = inOrderToFile(root, "w", filename, size)) < 0)
	{
		freeAll(root);
		return callError(status, "inOrderToFile");
	}
	replace(root);
	if ((status = inOrderToFile(root, "a", filename, size)) < 0)
	{
		freeAll(root);
		return callError(status, "inOrderToFile");
	}
	
	freeAll(root);

	return 0;
}

// Cisti memoriju
int freeAll(Position root)
{
	if (root == NULL) return 0;

	freeAll(root->left);
	freeAll(root->right);

	free(root);
	return 0;
}

// Printa odgovarajuce greske za errore
int callError(int code, char* location)
{
	switch (code)
	{
	case 0: return 0;
	case ARG_ERR:
		printf("Greska s argumentima! (%s)\n", location);
		return ARG_ERR;
	case MEM_ALLOC_ERR:
		printf("Greska pri alokaciji memorije! (%s)\n", location);
		return MEM_ALLOC_ERR;

	case FILE_ERR:
		printf("Greska pri otvaranju filea! (%s)\n", location);
		return FILE_ERR;
	default:
		return 0;
	}
}