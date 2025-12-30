#include <stdio.h>
#include <stdlib.h>

// AVL Tree Node yapısı
struct AVLNode {
    int data;
    struct AVLNode *left;
    struct AVLNode *right;
    int height;
};typedef struct AVLNode AVLNode;
// Yüksekliği hesaplayan yardımcı fonksiyon
int height(AVLNode *node){
    if (node == NULL)
        return 0;
    return node->height;
}

// Maksimum değeri döndüren yardımcı fonksiyon
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Yeni bir AVL düğümü oluşturan yardımcı fonksiyon
AVLNode *newNode(int data) {
    AVLNode *node = ( AVLNode *)malloc(sizeof(AVLNode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    node->height = 1; // her yeni bir düğümün yüksekliği kendisiyle beraber gelir
    return node;
}

// Sağa döndürme işlemi (Single Right Rotation)
AVLNode *rightRotate(AVLNode *z) {
    AVLNode *temp = z->left;
    z->left = temp->right;
    temp->right = z;


    // Yükseklikleri güncelle
    z->height = max(height(z->left), height(z->right)) + 1;
    temp->height = max(height(temp->left), height(temp->right)) + 1;

    return temp; // Yeni kökü döndür
}

// Sola döndürme işlemi (Single Left Rotation)

AVLNode *leftRotate(AVLNode *z){
    AVLNode *temp = z->right;
    z->right = temp->left;
    temp->left = z;

    z->height = max(height(z->left),height(z->right))+1;
    temp->height = max(height(temp->left), height(temp->right))+1;

    return temp ; // yeni kökü döndür
}

// Denge faktörü hesaplayan yardımcı fonksiyon
int getBalance(AVLNode *node) {
    if (node == NULL)
        return 0;
    return height(node->left) - height(node->right);
}

// AVL ağacına düğüm ekleme işlemi


AVLNode *insertTree(AVLNode *node, int data){
    //BST ekleme işlemi
    if(node == NULL)
        return newNode(data);
    if(data < node->data)
        node->left = insertTree(node->left, data);
    else if(data > node->data)
        node->right = insertTree(node->right, data);
    else //aynı datanın eklenmesine izin verme
        return node;

    //her yeni düğüm eklerken yükseklik güncellenmelidir

    node->height = max(height(node->left), height(node->right))+1;

    // denge faktörünü al 

    int balance = getBalance(node);

    // balance kaybedildiyse sağa veya sola döndürmeli
    //eger agac sola yatıksa sağa döndürmek gerekmektedir.
    if(balance>1){
        if(data < node->left->data)
            return rightRotate(node);
        else{  //eklenecek olan data agacın sol dugumunden daha buyukse solun sağı
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

    }

    // eger agac sağa yatıksa sola döndürmek gerekecek
    if(balance < -1)
    {
        if(data > node->right->data)
            return leftRotate(node);  //sola single rotation
        else{ //zig-zag
            node->right = rightRotate(node->right);
            return leftRotate(node);

        }

    }

    return node; // ağac artık dengede dugumu geri döndür
}

void printTree(AVLNode *root, int x){
    if(root != NULL){
        printTree(root->right, x+1);
        for(int i = 0; i<x; i++)
            printf(" ");
        printf("%d\n", root->data);
        printTree(root->left, x+1);
    }

}

int main(){
    AVLNode *root = NULL;

    root = insertTree(root,10);
    root = insertTree(root,20);
    root = insertTree(root,30);
    root = insertTree(root,40);
    root = insertTree(root,50);
    root = insertTree(root,25);

    printf("AVL Agaci :\n");
    printTree(root,0);

}






























































