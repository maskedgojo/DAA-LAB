#include <stdio.h>
#include <stdlib.h>

typedef struct SYMBOL {
    char alphabet;
    int frequency;
    struct SYMBOL *left, *right;
} SYMBOL;

SYMBOL* createNode(char a, int f) {
    SYMBOL* node = (SYMBOL*)malloc(sizeof(SYMBOL));
    node->alphabet = a;
    node->frequency = f;
    node->left = node->right = NULL;
    return node;
}

void inorder(SYMBOL* root) {
    if(root==NULL) return;
    inorder(root->left);
    if(root->alphabet!='#') printf("%c ",root->alphabet);
    inorder(root->right);
}

void swap(SYMBOL** a, SYMBOL** b) {
    SYMBOL* t=*a;*a=*b;*b=t;
}

typedef struct {
    SYMBOL** arr;
    int size;
} MinHeap;

MinHeap* createHeap(int n) {
    MinHeap* h=(MinHeap*)malloc(sizeof(MinHeap));
    h->arr=(SYMBOL**)malloc(n*sizeof(SYMBOL*));
    h->size=0;
    return h;
}

void heapify(MinHeap* h,int i) {
    int s=i;
    int l=2*i+1;
    int r=2*i+2;
    if(l<h->size && h->arr[l]->frequency<h->arr[s]->frequency) s=l;
    if(r<h->size && h->arr[r]->frequency<h->arr[s]->frequency) s=r;
    if(s!=i) {swap(&h->arr[i],&h->arr[s]);heapify(h,s);}
}

void insert(MinHeap* h,SYMBOL* node) {
    int i=h->size;
    h->arr[i]=node;
    h->size++;
    while(i!=0 && h->arr[(i-1)/2]->frequency>h->arr[i]->frequency) {
        swap(&h->arr[i],&h->arr[(i-1)/2]);
        i=(i-1)/2;
    }
}

SYMBOL* extractMin(MinHeap* h) {
    SYMBOL* root=h->arr[0];
    h->arr[0]=h->arr[h->size-1];
    h->size--;
    heapify(h,0);
    return root;
}

SYMBOL* buildHuffman(char alph[],int freq[],int n) {
    MinHeap* h=createHeap(n);
    for(int i=0;i<n;i++) insert(h,createNode(alph[i],freq[i]));
    while(h->size>1) {
        SYMBOL* x=extractMin(h);
        SYMBOL* y=extractMin(h);
        SYMBOL* z=createNode('#',x->frequency+y->frequency);
        z->left=x; z->right=y;
        insert(h,z);
    }
    return extractMin(h);
}

int main() {
    int n;
    scanf("%d",&n);
    char alph[n];
    int freq[n];
    for(int i=0;i<n;i++) scanf(" %c",&alph[i]);
    for(int i=0;i<n;i++) scanf("%d",&freq[i]);
    SYMBOL* root=buildHuffman(alph,freq,n);
    inorder(root);
    return 0;
}
