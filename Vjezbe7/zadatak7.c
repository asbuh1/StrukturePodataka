/*7. Napisati program koji pomoću vezanih listi (stabala) predstavlja strukturu direktorija.
Omogućiti unos novih direktorija i pod-direktorija, ispis sadržaja direktorija i
povratak u prethodni direktorij. Točnije program treba preko menija simulirati
korištenje DOS naredbi: 1- "md", 2 - "cd dir", 3 - "cd..", 4 - "dir" i 5 – izlaz.*/

#define _CRT_SECURE_NO_WARNINGS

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
int listAll(dirPos curr);
int freeAll(dirPos head);

int main()
{

	dirPos pos = makeHead();
	dirPos current = pos;
	stackPos stack = stackHead();


	makedir(current, "C:");
	current = cd("C:", current, stack);

	makedir(current, "Jaja");
	makedir(current, "Breskve");

	listAll(current);
	




	return 0;
}

stackPos stackHead()
{
	stackPos temp = (stackPos)malloc(sizeof(DirStack));
	temp->dir = NULL;
	temp->next = NULL;
	return temp;
}

dirPos cd(char* pathname, dirPos curr, stackPos headStack)
{
	if (pathname == NULL || curr == NULL || headStack == NULL) return NULL;

	char buffer[MAX_BUFFER] = { 0 };
	strcpy(buffer, pathname);
	
	dirPos wanted = cdEng(buffer, curr, headStack);
	
	if (wanted == NULL)
	{
		printf("Trazeni direktorij ne postoji!");
		return curr;
	}
	else return wanted;

}

dirPos cdBase(char* target, dirPos currDir)
{
	if (target == NULL || currDir->subDir == NULL) return NULL;

	dirPos temp = currDir->subDir;

	while (temp != NULL && strcmp(temp->name, target) != 0) temp = temp->siblingDir;

	return temp;

}

dirPos cdEng(char* target, dirPos curr, stackPos headStack)
{
	char* folder = strtok(target, "/");

	if (folder == NULL) return curr;

	if (strcmp(folder, ".") == 0) return cdEng(NULL, curr, headStack);
	else if(strcmp(folder, "..") == 0) 
	{
		dirPos old = pop(headStack);

		if (old == NULL) return cdEng(NULL, curr, headStack);

		dirPos end = cdEng(NULL, old, headStack);

		if(end == NULL)
		{
			push(headStack, old);
			return NULL;
		}
		return end;
	}

	dirPos folderTarget = cdBase(folder, curr);
	if (folderTarget == NULL) return NULL;

	push(headStack, curr);

	dirPos end = cdEng(NULL, folderTarget, headStack);

	if(end == NULL)
	{
		pop(headStack);
		return NULL;
	}

	return end;
}


int push(stackPos head, dirPos element)
{
	if (head == NULL || element == NULL) return -1;

	stackPos new = stackHead();

	new->dir = element;

	new->next = head->next;
	head->next = new;

	return 0;
}

dirPos pop(stackPos head)
{
	if (head == NULL || head->next == NULL) return NULL;

	stackPos temp = head->next;
	head->next = temp->next;

	dirPos tempDir = temp->dir;
	free(temp);


	return tempDir;
}

dirPos makeHead()
{
	dirPos head = (dirPos)malloc(sizeof(Directory));
	head->siblingDir = NULL;
	head->subDir = NULL;
	head->name = NULL;
	return head;
}

dirPos allocDir(char* name)
{
	dirPos temp = makeHead();
	
	char* allocName = (char*)malloc(sizeof(char) * strlen(name) + 1);
	
	strcpy(allocName, name);
	temp->name = allocName;

	return temp;
}

int makedir(dirPos currDir, char* name)
{
if (currDir == NULL || name == NULL) return -1;

dirPos new = allocDir(name);

if (currDir->subDir == NULL) currDir->subDir = new;
else
{
	dirPos temp = currDir->subDir;

	while (temp->siblingDir != NULL) temp = temp->siblingDir;

	temp->siblingDir = new;
}

return 0;
}

int listDir(dirPos curr)
{
	if (curr == NULL) return -1;

	(curr->name == NULL) ? printf("/\n") : printf("%s\n", curr->name);
	dirPos temp = curr->subDir;

	while(temp != NULL)
	{
		printf("\t%s\n", temp->name);
		temp = temp->siblingDir;
	}
	return 0;
}

int listAll(dirPos curr)
{
	if (curr == NULL) return 0;

	printf("%s\n", curr->name);

	listAll(curr->subDir);
	listAll(curr->siblingDir);
	
	return 0;
}

int freeAll (dirPos head)
{
	if (head == NULL) return 0;

	freeAll(head->subDir);
	freeAll(head->siblingDir);

	free(head);
	return 0;
}