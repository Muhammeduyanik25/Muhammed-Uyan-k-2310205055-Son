#include <stdlib.h>
#include <stdio.h>

struct node{
    int data;
    struct node *left;
    struct node *right;

};

typedef struct node BTREE;

//yeni dugum olustu, agac ilk dugum
BTREE *new_node(int veri){
    BTREE *new = (BTREE*)malloc(sizeof(BTREE));

    new->data = veri;
    new->left = new->right = NULL;

    return new;
}

//agaca ekleme 

BTREE *insert(BTREE *root, int veri){
    if(root != NULL){ //agacta veri var 
        if(veri < root->data)
            root->left = insert(root->left, veri);
        else
            root->right = insert(root->right, veri);
    }
    else
        root = new_node(veri);

        return root ;
}

int traverse(BTREE *root){  //print tree
    if( root != NULL){
        printf("%d\t",root->data);
        traverse(root->left);
        traverse(root->right);
    }
    else 
        return 0;
}



//agactaki sol cocuklar ile sag cocukların yerini degistiren fonk. 
int mirror(BTREE *root){
    if(root != NULL){  //sag ve sol alt cocuk..
        BTREE *temp;  //bos dugum 
        mirror(root->left);
        mirror(root->right);
        temp = root->right;  //swap 
        root->right = root->left;
        root->left = temp;
    }
    else
        return 0;
    
}



BTREE* minValueNode(BTREE* node) {
    BTREE* current = node;

    // Sol çocuğu olduğu sürece en küçük değer sola gitmeye devam eder
    while (current && current->left != NULL)
        current = current->left;

    return current;
}

//agactan dugum silme fonk

BTREE* delete(BTREE* root, int data) {
    if (root == NULL)
        return root;  //NULL

    if (data < root->data)  //silinecek data ?
        root->left = delete(root->left, data);
    else if (data > root->data)  //sagda araama yapmak ...
        root->right = delete(root->right, data);
    else {  // data == root->data, silinecek dugumu bulmuş ...  3 drum
        // 1. Durum: Yaprak düğüm, cocuk yok 
        if (root->left == NULL && root->right == NULL) {  //bst sol null  == sağ null 
            free(root);  //cocuk yok dogrudan sil .
            return NULL;
        }
        // 2. Durum: Tek çocuk
        else if (root->left == NULL) {  ///sagda
            BTREE* temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) { //solda
            BTREE* temp = root->left; 
            free(root);
            return temp;
        }
        // 3. Durum: İki çocuk
        else {
            BTREE* temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = delete(root->right, temp->data);
        }
    }
    return root;
}




//klavyeden -1 girilene kadar agaca veri ekleyen basit c kodu
int main (){

    BTREE *bst = NULL;
    int i = 0;
    while(i !=-1){
        printf("agaca veri eklemek icin sayi gir: ");
        scanf("%d" , &i);

        if(i != -1)
            bst = insert(bst, i);

    }

    traverse(bst); //pre
    printf("\n");
    bst =delete(bst,5);
    printf("\n");
    traverse(bst);
    printf("\n");
    mirror(bst); //sag <-> sol
    traverse(bst);  //pre
   
}

