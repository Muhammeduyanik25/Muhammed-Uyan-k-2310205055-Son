// AVL tree implementation in C

#include <stdio.h>
#include <stdlib.h>

// Create Node
struct Node {
  int key;
  struct Node *left;
  struct Node *right;
  int height;
};

int max(int a, int b);

// Calculate height
int height(struct Node *N) {
  if (N == NULL)
    return 0;
  return N->height;
}

int max(int a, int b) {
  return (a > b) ? a : b;
} 

// Create a node
struct Node *newNode(int key) {
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));
  node->key = key;
  node->left = NULL;
  node->right = NULL;
  node->height = 1;
  return (node);
}

// Right rotate
struct Node *rightRotate(struct Node *y) {
  struct Node *x = y->left;
  struct Node *T2 = x->right;

  x->right = y;
  y->left = T2;

  //update the height...
  y->height = max(height(y->left), height(y->right)) + 1;
  x->height = max(height(x->left), height(x->right)) + 1;

  return x;
}

// Left rotate
struct Node *leftRotate(struct Node *x) {
  struct Node *y = x->right;
  struct Node *T2 = y->left;

  y->left = x;
  x->right = T2;

  x->height = max(height(x->left), height(x->right)) + 1;
  y->height = max(height(y->left), height(y->right)) + 1;

  return y;
}

// Get the balance factor
int getBalance(struct Node *N) {
  if (N == NULL)
    return 0;   // 1     -  3 
  return height(N->left) - height(N->right); }

// Insert node
struct Node *insertNode(struct Node *node, int key) {
  // Find the correct position to insertNode the node and insertNode it
  if (node == NULL)
    return (newNode(key));

  if (key < node->key)
    node->left = insertNode(node->left, key);
  else if (key > node->key)
    node->right = insertNode(node->right, key);
  else
    return node;

  // Update the balance factor of each node and
  // Balance the tree            1          ,          1
  node->height = 1 + max(height(node->left),height(node->right));

  int balance = getBalance(node);
  if (balance > 1 && key < node->left->key)
    return rightRotate(node);

  if (balance < -1 && key > node->right->key)
    return leftRotate(node);

  if (balance > 1 && key > node->left->key) {
    node->left = leftRotate(node->left);
    return rightRotate(node);
  }

  if (balance < -1 && key < node->right->key) {
    node->right = rightRotate(node->right);
    return leftRotate(node);
  }

  return node;
}

struct Node *minValueNode(struct Node *node) {
  struct Node *current = node;

  while (current->left != NULL)
    current = current->left;
  return current;
}

// Delete a nodes
struct Node *deleteNode(struct Node *root, int key) {
  // Find the node and delete it
  if (root == NULL)
    return root;

  if (key < root->key)
    root->left = deleteNode(root->left, key);

  else if (key > root->key)
    root->right = deleteNode(root->right, key);
  else {
    if ((root->left == NULL) || (root->right == NULL)) {
      struct Node *temp = root->left ? root->left : root->right;

      if (temp == NULL) {
        temp = root;
        root = NULL;
      } else
        *root = *temp;
      free(temp);
    } else { 
      struct Node *temp = minValueNode(root->right);

      root->key = temp->key;

      root->right = deleteNode(root->right, temp->key);
    }
  }

  if (root == NULL)
    return root;

  // Update the balance factor of each node and
  // balance the tree
  root->height = 1 + max(height(root->left),
               height(root->right));

  int balance = getBalance(root);
  // balance kaybedildiyse sağa veya sola döndürmeli
    //eger agac sola yatıksa sağa döndürmek gerekmektedir.
    if(balance>1){
        if(key < root->left->key)
            return rightRotate(root);
        else{  //eklenecek olan data agacın sol dugumunden daha buyukse solun sağı
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
    }
    // eger agac sağa yatıksa sola döndürmek gerekecek
    if(balance < -1)
    {
        if(key > root->right->key)
            return leftRotate(root);  //sola single rotation
        else{ //zig-zag
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }
    }
    return root; // ağac artık dengede dugumu geri döndür
}

// Print the tree
void printInOrder(struct Node *root) {
  if (root != NULL) {
    
    printInOrder(root->left);
    printf("%d ", root->key);
    printInOrder(root->right);
  }
}


int main(){

	struct Node *agac=NULL;
	int key,secim;

	printf("Veri giriniz... Cikis icin -1 basiniz..");
	scanf("%d",&key);

	while(key!=-1){
		agac=insertNode(agac,key);
		scanf("%d",&key);
	}

	do{
		printf("\n1-Insert\n2-Height\n3-Inorder\n4-Delete\n5-Exit\nSeciminiz..?\n");
		scanf("%d",&secim);
		switch(secim){
			case 1:
				printf("Veri giriniz..");
				scanf("%d",&key);
				agac=insertNode(agac,key);
				printf("Veri Eklendi...\n");
        printInOrder(agac);
				break;
			case 2:
				//printf("Height=%d",height(agac));
				printf("Height=%d",agac->height);
				break;
			case 3:
				printInOrder(agac);
				break;
			case 4:
        printf("agactan silmek istediginiz veri:");
        scanf("%d",&key);
				deleteNode(agac,key);
        printf("Veri silindi...\n");
				break;
      case 5:
				exit(1);
			default:
				printf("Hatali Secim...");
				break;
		}
	}while(1);
	return 0;
}