/*7. Napisati program koji pomoću vezanih listi (stabala) predstavlja strukturu direktorija.
Omogućiti unos novih direktorija i pod-direktorija, ispis sadržaja direktorija i
povratak u prethodni direktorij. Točnije program treba preko menija simulirati
korištenje DOS naredbi: 1- "md", 2 - "cd dir", 3 - "cd..", 4 - "dir" i 5 – izlaz.*/

#define _CRT_SECURE_NO_WARNINGS

#define ARG_ERR -1
#define MEM_ALLOC_ERR -2

#define MAX_BUFFER 1024

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct _Directory;
typedef struct _Directory* dirPos;
typedef struct _Directory
{
	char* name;
	dirPos subDir;
	dirPos siblingDir;
}Directory;

struct _DirStack;
typedef struct _DirStack* stackPos;
typedef struct _DirStack
{
	dirPos dir;
	stackPos next;
}DirStack;

int push(stackPos head, dirPos element);
dirPos pop(stackPos head);
int makedir(dirPos currDir, char* name);
dirPos allocDir(char* name);
dirPos makeHead();
dirPos cdBase(char* target, dirPos currDir);
dirPos cdEng(char* target, dirPos curr, stackPos headStack);
dirPos cd(char* pathname, dirPos curr, stackPos headStack);
int listDir(dirPos curr);
stackPos stackHead();
int freeDir(dirPos head);
int freeStack(stackPos head);
char* getInput();
int menuList(dirPos current, stackPos stack);
int callError(int code, char* location);

int main()
{

	dirPos pos = makeHead();
	dirPos current = pos;
	stackPos stack = stackHead();


	makedir(current, "C:");
	current = cd("C:", current, stack);

	makedir(current, "Jaja");
	makedir(current, "Breskve");


	menuList(current, stack);

	freeDir(pos);
	freeStack(stack);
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

	default:
		return 0;
	}
}

// Stvara head za stack
stackPos stackHead()
{
	stackPos temp = (stackPos)malloc(sizeof(DirStack));
	if (temp == NULL) return NULL;

	temp->dir = NULL;
	temp->next = NULL;
	return temp;
}

// Potpuni cd sa pokusajem funkcija cda
dirPos cd(char* pathname, dirPos curr, stackPos headStack)
{
	if (pathname == NULL || curr == NULL || headStack == NULL) return NULL;

	char buffer[MAX_BUFFER] = { 0 };
	strcpy(buffer, pathname);

	dirPos wanted = cdEng(buffer, curr, headStack);

	if (wanted == NULL)
	{
		printf("Trazeni direktorij ne postoji!\n");
		return curr;
	}
	else return wanted;

}

// Trazi pathname medu sibling direktorijima
dirPos cdBase(char* target, dirPos currDir)
{
	if (target == NULL || currDir->subDir == NULL) return NULL;

	dirPos temp = currDir->subDir;

	while (temp != NULL && strcmp(temp->name, target) != 0) temp = temp->siblingDir;

	return temp;

}

// Kroz path tipa "x/y/z" ili slicno prolazi kroz stablo
dirPos cdEng(char* target, dirPos curr, stackPos headStack)
{
	char* folder = strtok(target, "/");

	if (folder == NULL) return curr;

	if (strcmp(folder, ".") == 0) return cdEng(NULL, curr, headStack);
	else if (strcmp(folder, "..") == 0)
	{
		dirPos old = pop(headStack);

		if (old == NULL) return cdEng(NULL, curr, headStack);

		dirPos end = cdEng(NULL, old, headStack);

		if (end == NULL)
		{
			callError(push(headStack, old), "cdEng");
			return NULL;
		}
		return end;
	}

	dirPos folderTarget = cdBase(folder, curr);
	if (folderTarget == NULL) return NULL;

	callError(push(headStack, curr), "cdEng");

	dirPos end = cdEng(NULL, folderTarget, headStack);

	if (end == NULL)
	{
		pop(headStack);
		return NULL;
	}

	return end;
}

// Push na stog
int push(stackPos head, dirPos element)
{
	if (head == NULL || element == NULL) return ARG_ERR;

	stackPos new = stackHead();
	if (new == NULL) return MEM_ALLOC_ERR;

	new->dir = element;

	new->next = head->next;
	head->next = new;

	return 0;
}

// Pop sa stoga
dirPos pop(stackPos head)
{
	if (head == NULL || head->next == NULL) return NULL;

	stackPos temp = head->next;
	head->next = temp->next;

	dirPos tempDir = temp->dir;
	free(temp);


	return tempDir;
}

// Stvara prazni pokazivac tipa dirPos
dirPos makeHead()
{
	dirPos head = (dirPos)malloc(sizeof(Directory));
	if (head == NULL) return NULL;

	head->siblingDir = NULL;
	head->subDir = NULL;
	head->name = NULL;
	return head;
}

// Stvara pokazivac na direktorij (alocira ime)
dirPos allocDir(char* name)
{
	if (name == NULL) return NULL;

	dirPos temp = makeHead();

	if (temp == NULL) return NULL;

	char* allocName = (char*)malloc(sizeof(char) * strlen(name) + 1);
	if (allocName == NULL)
	{
		free(temp);
		return NULL;
	};

	strcpy(allocName, name);
	temp->name = allocName;

	return temp;
}

// imitira md, radi direktorij unutar trenutnog
int makedir(dirPos currDir, char* name)
{
	if (currDir == NULL || name == NULL) return ARG_ERR;

	dirPos new = allocDir(name);

	if (new == NULL) return MEM_ALLOC_ERR;

	if (currDir->subDir == NULL) currDir->subDir = new;
	else
	{
		dirPos temp = currDir->subDir;
		while(1)
		{
			if(strcmp(temp->name, new->name) == 0)
			{
				printf("Direktorij vec postoji!\n");
				free(new->name);
				free(new);
				return 0;
			}

			if (temp->siblingDir == NULL) break;

			temp = temp->siblingDir;
		}

		temp->siblingDir = new;
	}

	return 0;
}

// Trazi unos od korisnika
char* getInput()
{
	char buffer[MAX_BUFFER] = { 0 };
	char cleanBuffer[MAX_BUFFER] = { 0 };
	
	while (1) {
		printf("Unesite ime direktorija!:\n");

		fgets(buffer, MAX_BUFFER, stdin);
		if(sscanf(buffer, " %[^\n]", cleanBuffer) == 1) break;
	}
	char* temp = (char*)malloc(strlen(cleanBuffer) + 1);

	if (temp == NULL) return NULL;

	strcpy(temp, cleanBuffer);

	return temp;
}


// UI
int menuList(dirPos current, stackPos stack)
{
	char* menu[] = { "md", "cd dir","cd ..", "dir", "izlaz" };
	int length = sizeof(menu) / sizeof(menu[0]);

	int exit = 1;

	printf("Emulacija dos naredbi!\n");
	while (exit) {
		printf("\n--------------------\n");
		for (int i = 0; i < length; i++) printf("%d. %-6s\n", i + 1, menu[i]);
		printf("--------------------\n");
		int choice = 0;
		char buffer[MAX_BUFFER] = { 0 };
		while (1)
		{
			fgets(buffer, MAX_BUFFER, stdin);
			if (sscanf(buffer, "%d", &choice) == 1)
			{
				if (choice >= 1 && choice <= length) break;
			}
		}

		switch (choice)
		{
		case 1:
		{
			char* name = getInput();
			if (name == NULL)
			{
				callError(MEM_ALLOC_ERR, "menuList");
				break;
			}

			callError(makedir(current, name), "menuList");
			callError(listDir(current), "menuList");
			printf("\n");
			free(name);
			break;
		}

		case 2:
		{
			char* name = getInput();
			if (name == NULL)
			{
				callError(MEM_ALLOC_ERR, "menuList");
				break;
			}
			current = cd(name, current, stack);
			free(name);
			break;
		}
		case 3:
		{
			current = cd("..", current, stack);
			break;
		}
		case 4:
		{
			listDir(current);
			break;
		}
		case 5:
		{
			exit = 0;
			break;
		}

		default: break;
		}
	}
	return 0;
}


// Imitira dir, ispisuje siblinge unutar trenutnog parent direktorija
int listDir(dirPos curr)
{
	if (curr == NULL) return ARG_ERR;

	(curr->name == NULL) ? printf("/\n") : printf("%s\n", curr->name);
	dirPos temp = curr->subDir;

	while (temp != NULL)
	{
		printf("\t%s\n", temp->name);
		temp = temp->siblingDir;
	}
	return 0;
}

// Osloboda stablo
int freeDir(dirPos head)
{
	if (head == NULL) return 0;

	freeDir(head->subDir);
	freeDir(head->siblingDir);

	free(head->name);
	free(head);
	return 0;
}

// Osloboda stack
int freeStack(stackPos head)
{
	if (head == NULL) return 0;

	freeStack(head->next);
	free(head);

	return 0;
}