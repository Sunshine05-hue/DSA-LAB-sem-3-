#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node* next;
};

struct node* head = NULL;

void insert_begining(int data);
void insert_end(int data);
void insert_middle(int data, int position);
void deletion_beginning();
void delete_middle(int position);
void delete_end();
void search(int key);
void display();
int get_length(); // Added helper function to determine the "end" position dynamically

void insert_begining(int data) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Memory is not allocated.\n");
        return;
    }
    new_node->data = data;
    new_node->next = head;
    head = new_node;
}

void insert_end(int data) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Memory is not allocated.\n");
        return;
    }
    new_node->data = data;
    new_node->next = NULL;
    
    if (head == NULL) {
        head = new_node;
        return; 
    }
    
    struct node* current = head;
    while (current->next != NULL) {
        current = current->next;    
    }
    current->next = new_node;
}

void insert_middle(int data, int position) {
    if (position < 1) {
        printf("kya bhaii??\n");
        return;
    }
    if (position == 1) {
        insert_begining(data);
        return;
    }
    
    struct node* current = head;
    for (int i = 1; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }
    if (current == NULL) {
        printf("invalid position!\n");
        return;
    }
    
    struct node* new_node = (struct node*) malloc(sizeof(struct node)); 
    if (new_node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    new_node->data = data;
    new_node->next = current->next;
    current->next = new_node;
}

void deletion_beginning() {
    if (head == NULL) {
        printf("The linklist is empty.\n");
        return; 
    }
    struct node* temp = head;
    head = head->next;
    free(temp);
}
 
void delete_end() {
    if (head == NULL) {
        printf("The linklist is empty.\n");
        return;
    }
    if (head->next == NULL) {
        free(head);
        head = NULL;
        return;
    }
    struct node* current = head;
    while (current->next->next != NULL) {
        current = current->next;
    }
    free(current->next);
    current->next = NULL;
}

void delete_middle(int position) {
    if (position < 1 || head == NULL) {
        printf("not possible bro!!\n");
        return;
    }
    if (position == 1) {
        deletion_beginning(); 
        return;
    }
    
    struct node* current = head;
    for (int i = 1; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }
    if (current == NULL || current->next == NULL) {
        printf("try another position cutiee.\n");   
        return; 
    }
    
    struct node* temp = current->next;
    current->next = temp->next;
    free(temp);
}

void search(int key) {
    struct node* current = head;
    int position = 1;
    while (current != NULL) {
        if (current->data == key) {
            printf("found at %d\n", position);
            return;
        }
        current = current->next;
        position++;
    }
    printf("Not found !!\n");
}

void display() {
    struct node* current = head;
    if (current == NULL) {
        printf("List is empty.\n");
        return;
    }
    printf("List: ");
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void reverse() {
    if (head == NULL) {
        printf("The list is empty. Nothing to reverse!\n");
        return;
    }
    
    struct node* prev = NULL;
    struct node* current = head;
    struct node* next_node = NULL;
    
    while (current != NULL) {
        next_node = current->next;  
        current->next = prev;       
        prev = current;             
        current = next_node;        
    }
    
    head = prev; 
    printf("List reversed successfully!\n");
}


int get_length() {
    int count = 0;
    struct node* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

int main() {
    int choice, data, position, key, total_elements;

    while (1) {
        printf("\n--- LINKED LIST OPERATIONS ---\n");
        printf("1. Smart Insert (By Position)\n");
        printf("2. Smart Delete (By Position)\n");
        printf("3. Search for an Element\n");
        printf("4. Display List\n");
        printf("5. Reverse list \n ");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                printf("Enter position: ");
                scanf("%d", &position);

                total_elements = get_length();

                if (position == 1) {
                    printf("[Routing to: insert_begining]\n");
                    insert_begining(data);
                } 
                else if (position == total_elements + 1) {
                    printf("[Routing to: insert_end]\n");
                    insert_end(data);
                } 
                else {
                    printf("[Routing to: insert_middle]\n");
                    insert_middle(data, position);
                }
                display();
                break;

            case 2:
                if (head == NULL) {
                    printf("The linklist is empty.\n");
                    break;
                }
                printf("Enter position to delete: ");
                scanf("%d", &position);

                total_elements = get_length();

                if (position == 1) {
                    printf("[Routing to: deletion_beginning]\n");
                    deletion_beginning();
                } 
                else if (position == total_elements) {
                    printf("[Routing to: delete_end]\n");
                    delete_end();
                } 
                else {
                    printf("[Routing to: delete_middle]\n");
                    delete_middle(position);
                }
                display();
                break;

            case 3:
                printf("Enter element to search: ");
                scanf("%d", &key);
                search(key);
                break;

            case 4:
                display();
                break;
                
            case 5:
            	printf("Routing to reverse:  \n ");
			    reverse();    
				display();
				break;
				
            case 6:
                printf("Exiting program. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice! Please choose between 1 and 5.\n");
        }
    }
    return 0;
}