# include <stdio.h>
# include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* right;
    struct Node* down;
}Node;

Node* createNode(int data){
    Node* n = malloc(sizeof(Node));
    n->data = data;
    n->right = NULL;
    n->down = NULL;
    return n;
}

typedef struct{
    int layer;
    Node* head[100];
}skipList;

void createHead(skipList* sl){
    sl->layer = 1;
    sl->head[0] = createNode(-1);
    for(int i=1; i<100; i++){
        (*sl).head[i] = NULL;
    }
}

Node* fastGet(skipList* sl, int data){
    Node* current = sl->head[sl->layer - 1];
    while(current != NULL){
        if(current->right != NULL && current->right->data >= data)
            current = current->right;
        else if(current->data == data && current->down == NULL)
            return current;
        current = current->down;
    }
    return NULL;
}

Node* slowGet(skipList* sl, int data){
    Node* current = sl->head[0]->right;
    while(current != NULL){
        if(current->data == data)
        return current;
        else 
        current = current->right;
    }
     return NULL;
}

void insert(skipList* sl, int data, char* coin, int* coinIndex){
    Node* update[100];
    Node* current = sl->head[sl->layer - 1];
    for(int i = sl->layer- 1; i >= 0; i--){
        while (current->right != NULL && current->right->data >= data)
            current = current->right;
        update[i] = current;      //To remember previous node at each level
        current = current->down;  //Move down if it is not null
    }
     
    Node* down = NULL;            
    int level = 0;
    do{
        Node* n = createNode(data);    
        n->right = update[level]->right;
        update[level]->right = n;
        n->down = down;
        down = n;
        level++;
        if(level >= sl->layer){  //new level added to previos layers
            sl->head[level] = createNode(-1);
            sl->head[level]->down = sl->head[level - 1];
            sl->layer++;         //normal 100 to 101 
            update[level] = sl->head[level];
        }
    }while(coin[*coinIndex] == '1' && (*coinIndex)++);
    (*coinIndex)++;  //do while loop>> we wanna at least insert bottom layer
}

void removeNode(skipList* sl, int value){
    for(int i = sl->layer - 1; i >= 0; i--){
    Node* current = sl->head[i];
        while(current->right != NULL && current->right->data >value){
            current = current->right;
        }
        if(current->right != NULL && current->right->data == value){
            Node* temp = current->right;
            current->right = temp->right;  //current->right is not temp anymore, change pointer
            free(temp);
        }
    }
}
     
int main(){
    skipList sl;
    createHead(&sl);  //address of sl
    int M;
    scanf("%d", &M);
    char coin[100000];
    scanf("%s", coin);
    int coinIndex = 0;
    while(M--){
        int t, k;
        scanf("%d %d", &t, &k);
        if(t == 1){
            Node* result = fastGet(&sl, k);
            if(result) 
            printf("%d\n", result->data);
            else 
            printf("-1\n");
        }
        else if(t == 2){
            Node* result = slowGet(&sl, k);
            if (result) 
            printf("%d\n", result->data);
            else 
            printf("-1\n");
        }
        else if(t == 3){
            insert(&sl, k, coin, &coinIndex);
        }
        else if(t == 4){
            removeNode(&sl, k);
        }
    }
}