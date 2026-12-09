/*8. Napisati program koji omogućava rad s binarnim stablom pretraživanja. Treba
omogućiti unošenje novog elementa u stablo, ispis elemenata (inorder, preorder, postorder i
level order), brisanje i pronalaženje nekog elementa.*/

#define _CRT_SECURE_NO_WARNINGS

#define MAX_BUFFER 1024

#define ARG_ERR (-1)
#define MEM_ALLOC_ERR (-2)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct _bTree;
typedef struct _bTree* Position;
typedef struct _bTree
{
	Position left;
	Position right;
	int value;
}bTree;

struct _q;
typedef struct _q* qPos;
typedef struct _q
{
	Position tree;
	qPos next;
}Q;

int getNumChoice();
int printMenu(char** menuList, int size);
int menu(Position* root);

Position search(Position root, int value);
Position add(Position root, int value);
Position make(int value);
Position delete(Position root, int value);
Position findMin(Position root);

qPos makeQElement(Position tree);
Position deQ(qPos head, qPos* tail);
int enQ(qPos* tail, Position tree);

int inOrder(Position root);
int preOrder(Position root);
int postOrder(Position root);
int levelOrder(Position root);
int levelOrderRun(qPos head, qPos* tail);

int callError(int code, char* location);
int freeAll(Position root);

int main()
{
	Position root = NULL;
	printf("BST");
	menu(&root);
	
	freeAll(root);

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

// UI
int menu(Position* root)
{
	char* mainMenu[] = { "Unesi", "Ispis", "Pronadi", "Obrisi" };
	char* printMenuList[] = { "Inorder", "Preorder", "Postorder", "Level" };

	int sizeMain = (int)(sizeof(mainMenu) / sizeof(mainMenu[0]));
	int sizePrint = (int)(sizeof(printMenuList) / sizeof(printMenuList[0]));

	printMenu(mainMenu, sizeMain);
	int choice = getNumChoice();

	switch(choice)
	{
	case 1:
	{
		printf("Unesi broj: ");
		int input = getNumChoice();
		*root = add(*root, input);
		break;
	}
	case 2:
	{
		printf("\n\n\n");
		printf("Ispis\n");
		printMenu(printMenuList, sizePrint);
		int printChoice = getNumChoice();
		switch(printChoice)
		{
		case 1:
		{
			callError(inOrder(*root), "Print");
			break;
		}
		case 2:
		{
			callError(preOrder(*root), "Print");
			break;
		}
		case 3:
		{
			callError(postOrder(*root), "Print");
			break;
		}
		case 4:
		{
			callError(levelOrder(*root), "Print");
			break;
		}
		default: break;
		}
		break;
	}
	case 3:
	{
		printf("\n\nNapisi trazeni broj: ");
		int find = getNumChoice();
		Position found = search(*root, find);
		if (found != NULL) printf("Pronaden je element! %d\n", found->value);
		else printf("Trazeni element ne postoji!\n");
		break;

	}
	case 4:
	{
		printf("\n\nNapisit trazeni broj (za brisanje): ");
		int find = getNumChoice();
		*root = delete(*root, find);
		break;
	}
	default:
		return 0;
	}
	return menu(root);
}

// Cisti stablo
int freeAll(Position root)
{
	if (root == NULL) return 0;

	freeAll(root->left);
	freeAll(root->right);

	free(root);

	return 0;
}

// Birac za broj
int getNumChoice()
{
	char buffer[MAX_BUFFER] = { 0 };
	int choice = 0;

	fgets(buffer, MAX_BUFFER, stdin);
	while (sscanf(buffer, "%d", &choice) != 1)
	{
		printf("Upisite broj!:\n");
		fgets(buffer, MAX_BUFFER, stdin);
	}
	return choice;
}

// Ispisuje elementa menija
int printMenu(char** menuList, int size)
{
	printf("\n--------------------\n");
	for (int i = 0; i < (size); i++)printf("%d. %s\n", i + 1, menuList[i]);
	printf("0. Izlaz\n");
	printf("--------------------\n: ");

	return 0;
}

// Stvara element reda
qPos makeQElement(Position tree)
{
	qPos temp = (qPos)malloc(sizeof(Q));
	if (temp == NULL) return NULL;
	temp->next = NULL;
	temp->tree = tree;

	return temp;
}

// dodaje element na kraj reda
int enQ(qPos* tail, Position tree)
{
	if (tree == NULL) return 0;

	qPos temp = makeQElement(tree);
	if (temp == NULL) return MEM_ALLOC_ERR;

	(*tail)->next = temp;
	(*tail) = (*tail)->next;

	return 0;
}

// Skida element sa pocetka reda
Position deQ(qPos head, qPos* tail)
{
	if (head->next == NULL) return NULL;

	Position temp = head->next->tree;
	qPos toFree = head->next;
	head->next = toFree->next;

	if (head->next == NULL) *tail = head;

	free(toFree);

	return temp;
}

// Level order
int levelOrder(Position root)
{
	if (root == NULL) return ARG_ERR;

	qPos head = makeQElement(NULL);
	if (head == NULL) return MEM_ALLOC_ERR;
	qPos tail = head;

	int status = enQ(&tail, root);
	if (status == 0) status = levelOrderRun(head, &tail);

	while (head->next != NULL) deQ(head, &tail);

	free(head);
	return status;
}
// Sami loop za level order
int levelOrderRun(qPos head, qPos* tail)
{
	if (head->next == NULL) return 0;

	int status = 0;
	Position temp = deQ(head, tail);
	printf("%d\n", temp->value);

	if((status = enQ(tail, temp->left)) < 0) return status;
	if ((status = enQ(tail, temp->right)) < 0) return status;

	return levelOrderRun(head, tail);
}

// inorder
int inOrder(Position root)
{
	if (root == NULL) return 0;

	inOrder(root->left);
	printf("%d\n", root->value);
	inOrder(root->right);

	return 0;

}

// preorder
int preOrder(Position root)
{
	if (root == NULL) return 0;

	printf("%d\n", root->value);
	preOrder(root->left);
	preOrder(root->right);

	return 0;

}

// Postorder
int postOrder(Position root)
{
	if (root == NULL) return 0;

	postOrder(root->left);
	postOrder(root->right);

	printf("%d\n", root->value);
	return 0;
}

// Stvara novi list
Position make(int value)
{
	Position temp = (Position)malloc(sizeof(bTree));
	if (temp == NULL) return NULL;
	temp->left = NULL;
	temp->right = NULL;
	temp->value = value;

	return temp;
}

// Dodaje novi list
Position add(Position root, int value)
{
	if (root == NULL) return make(value);

	if (root->value > value) root->left = add(root->left, value);
	else if (root->value < value) root->right = add(root->right, value);

	return root;
}

// Trazi odgovorajuci list
Position search(Position root, int value)
{
	if (root == NULL || root->value == value) return root;

	if (root->value > value) return search(root->left, value);
	else return search(root->right, value);
}

// Brise trazeni list
Position delete(Position root, int value)
{
	if (root == NULL) return NULL;

	if (root->value > value) root->left = delete(root->left, value);
	else if (root->value < value) root->right = delete(root->right, value);
	else
	{
	if(root->left == NULL && root->right == NULL)
	{
		free(root);
		return NULL;
	}
	else if(root->left != NULL && root->right != NULL)
	{
		Position temp = findMin(root->right);
		root->value = temp->value;
		root->right = delete(root->right, temp->value);
	}
	else
	{
		Position temp = NULL;
		temp = ((root->left != NULL) ? root->left : root->right);
		free(root);
		return temp;
	}

	}

	return root;
}

// Trazni najmanji list za slucaj gdje brisani element ima 2 djeteta
Position findMin(Position root)
{
	if (root == NULL) return NULL;
	else if (root->left == NULL) return root;

	return findMin(root->left);
}
