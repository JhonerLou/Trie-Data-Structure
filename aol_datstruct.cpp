#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 26

struct data{
    char word[105];
    char desc[105];
    struct data* child[SIZE];
}*root;

struct data* newNode(char word[], char desc[]){
    struct data* node = (struct data*)malloc(sizeof(struct data));
    strcpy(node->word, word);
    strcpy(node->desc, desc);
    
    for (int i = 0; i < SIZE; i++){
        node->child[i] = NULL;
    }
    
    return node;
}

struct data* insert(struct data* root, char word[], char desc[]){
    if (root == NULL){
        root = newNode("", "");
    }
    
    struct data* node = root;
    int len = strlen(word);
    for (int i = 0; i < len; i++) {
        int index = word[i] - 'a';
        if (!node->child[index]){
            node->child[index] = newNode("", "");
        }
        node = node->child[index];
    }

    strcpy(node->word, word);
    strcpy(node->desc, desc);
    return root;
}

struct data* search(struct data* root, char word[]){
    if (root == NULL){
        return NULL;
    }
    
    struct data* curr = root;
    int len = strlen(word);
    for (int i = 0; i < len; i++){
        int idx = word[i] - 'a';
        
        if (curr->child[idx] == NULL){
            return NULL;
        }
        
        curr = curr->child[idx];
    }
    
    return curr;
}

int i = 1;

void print(struct data* root, char* word, int level){
    if (root == NULL) {
        return;
    }
    
    if (strlen(root->word) > 0) {
        word[level] = '\0';
        printf("%d: %s\n", i++, root->word);
    }
    
    for (int i = 0; i < SIZE; i++) {
        if (root->child[i] != NULL) {
            word[level] = i + 'a';
            print(root->child[i], word, level + 1);
        }
    }
}

void menu(){
    printf ("1. Release a new slang word\n");
    printf ("2. Search a slang word\n");
    printf ("3. View all slang words starting with a certain prefix word\n");
    printf ("4. View all slang words\n");
    printf ("5. Exit\n");
}

int main (){
    
    int flag = 1;
    while (flag){
//        system("cls");
        menu();        
        int choice;
        do {
            printf (">> ");
            scanf ("%d", &choice); getchar();
            
            if (choice == 1){
                char str[105];
                char desc[105];
                printf ("Input a new slang word [Must be more than 1 characters and contains no space]: ");
                scanf ("%s", str); getchar();
                printf ("Input a new slang word description [Must be more than 2 words]: ");
                scanf (" %[^\n]", desc); getchar();
                root = insert(root, str, desc);
                printf ("Successfully updated a slang word.\n");
            } else if (choice == 2){
                char str[105];
                printf ("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
                scanf ("%s", str); getchar();
                struct data* find = search(root, str);
                if(find != NULL){
                    printf ("Slang word  : %s\n", find->word);
                    printf ("Description : %s\n", find->desc);
                } else {
                    printf ("There is no word \"%s\" in the dictionary\n", str);
                }
            } else if (choice == 3){
                i = 1;
                char word[105];
                printf ("Input a prefix to be searched: ");
                scanf ("%s", word); getchar();    
                int len = strlen(word);
                
                struct data* find = search(root, word);
                if(find != NULL){
                    printf("Words starts with \"%s\":\n", word);
                    print(find, word, len);
                } else {
                    printf("There is no prefix \"%s\" in the dictionary.\n", word);
                }
            } else if (choice == 4){
                i = 1;
                if (root == NULL){
                    printf ("There is no slang word yet in the dictionary.\n");
                } else {
                    char word[105];
                    print(root, word, 0);
                }
            } else if (choice == 5){
                printf ("Thank you... Have a nice day :)\n");
                flag = 0;
            }
        } while (choice < 1 || choice > 5);
    }
    
    return 0;
}

