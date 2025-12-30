#include <stdio.h>
#include <stdlib.h> //bu kütüphane malloc için kullanilmalidir
//liste,stack,queue,agac hep yapi tanimlariz
struct node{
    int data;
    struct node *left;
    struct node *right;
};

typedef struct node *BTREE; //struct node türünde yani dugum turunde bir BTREE adinda gösterici tanimladim,artık struct node yok
BTREE insert(BTREE root,int veri){
    if(root==NULL){  //agac diye birsey yok, bir tane bile dugum yok
        BTREE new = malloc(sizeof(BTREE));
        new->left = new->right = NULL;
        new->data = veri;
        return new;  //rootu return ettik 
    }//sirali ekleyelim
    if(root->data<veri){//roottan buyuk veri geldi,saga, recursive yapi ile veri(dugum) eklerim
        root->right = insert(root->right,veri);
        return root;
    }else{
        root->left = insert(root->left,veri);
        return root;
    }
    
}

//agactaki düğümlerin datalarini ekranda görebilmek için travers ediyorum, agaci gezeceğim.
//3 yol var : Inorder-Preorder-Postorder

int traverse(BTREE root){ //yalnızca ağaci parametre olarak aldim onu gezecegim
    if(root==NULL)
        return 0;
    traverse(root->left);
    printf("%d\t",root->data);
    traverse(root->right);
    
}

//agactaki düğüm sayisini bulan fonk.

int size(BTREE root){  //left alt agac + sağ alt agac +1 
    if(root==NULL)
        return 0;
    return size(root->left)+1+size(root->right);
}
//tek yaptiğimiz yineli şekilde agacin soluna ve sagina erişmek, datalarin tümünü okumak burada recursive fonk ile daima sol ve sag alt agaclara gidilir

//agactaki parentlarin sayisini bulan fonk, sol ve sagda en az bir cocuk olmalı,sol ve sag null ise leaftir
int countParents(BTREE root){
    int parent_say = 0; //bu bir counter değişken
    if(root==NULL)
        return 0;
    if(root->left!=NULL || root->right!=NULL)
        parent_say ++; //leaf değil... 
    parent_say += countParents(root->left);
    parent_say += countParents(root->right);
    return parent_say;

}

//geriye sayaci döndürür
//yine recursive yapi ile her seferinde agacın sol ve sag brachlerine bakar, parent olmasi için bir çocuk yeterli
//aranan deger agacta var ise 1 yok ise -1 döndüren fonksiyon
int ara(BTREE root,int aranan){
    if(root==NULL)
        return -1;   //agacta veri yok
    if(root->data == aranan)
        return 1;
    if(ara(root->right,aranan)==1) 
        return 1;
    if(ara(root->left,aranan)==1)
        return 1;
    return -1;
}
int main() {
    BTREE myroot = NULL; //BTREE türünden myroot adinda br agac tanimladim ama NULL
    myroot=insert(myroot,25); //myroot adindaki ağacıma insert fonk kullanrak düğümler atyorum. bu 25 agacın rootudur, ilk onu ekledim

    myroot=insert(myroot,5);
    myroot=insert(myroot,23);
    myroot=insert(myroot,18);
    myroot=insert(myroot,45);
    myroot=insert(myroot,63);
    myroot=insert(myroot,31);
    myroot=insert(myroot,31);


    traverse(myroot);
    printf("\nagactaki dugumlerin sayisi = %d",size(myroot));
    
    int parent = countParents(myroot);
    printf("\nagactaki parentlerin sayisi = %d",parent);
    printf("\narama fonk dönen sonuc = %d",ara(myroot,63));

}

//16.11.2023 datastructers-tree












