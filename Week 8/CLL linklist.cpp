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
int get_length();

void insert_begining(int data) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Memory is not allocated.\n");
        return;
    }
    new_node->data = data;
    
    if (head == NULL) {
        head = new_node;
        new_node->next = head; // Point to itself
        return;
    }
    
    // Find the last node to update its next pointer to the new head
    struct node* current = head;
    while (current->next != head) {
        current = current->next;
    }
    
    new_node->next = head;
    current->next = new_node;
    head = new_node; // Update head
}

void insert_end(int data) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Memory is not allocated.\n");
        return;
    }
    new_node->data = data;
    
    if (head == NULL) {
        head = new_node;
        new_node->next = head;
        return; 
    }
    
    struct node* current = head;
    while (current->next != head) {
        current = current->next;    
    }
    current->next = new_node;
    new_node->next = head; // Point last node back to head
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
    // Track count because looping back to head makes boundary tracking essential
    for (int i = 1; i < position - 1; i++) {
        current = current->next;
        if (current == head) {
            printf("invalid position!\n");
            return;
        }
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
    
    if (head->next == head) { // Only one element in the list
        free(head);
        head = NULL;
        return;
    }
    
    // Find the last node to update its link to the new head
    struct node* current = head;
    while (current->next != head) {
        current = current->next;
    }
    
    head = head->next;
    current->next = head;
    free(temp);
}
 
void delete_end() {
    if (head == NULL) {
        printf("The linklist is empty.\n");
        return;
    }
    if (head->next == head) { // Only one element
        free(head);
        head = NULL;
        return;
    }
    
    struct node* current = head;
    while (current->next->next != head) {
        current = current->next;
    }
    
    struct node* temp = current->next;
    current->next = head; // Point second-to-last node back to head
    free(temp);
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
    for (int i = 1; i < position - 1; i++) {
        current = current->next;
        if (current->next == head) {
            printf("try another position cutiee.\n");   
            return; 
        }
    }
    
    struct node* temp = current->next;
    current->next = temp->next;
    free(temp);
}

void search(int key) {
    if (head == NULL) {
        printf("Not found !!\n");
        return;
    }
    
    struct node* current = head;
    int position = 1;
    do {
        if (current->data == key) {
            printf("found at %d\n", position);
            return;
        }
        current = current->next;
        position++;
    } while (current != head);
    
    printf("Not found !!\n");
}

void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    
    struct node* current = head;
    printf("List: ");
    do {
        printf("%d -> ", current->data);
        current = current->next;
    } while (current != head);
    printf("(head : %d)\n", head->next);
}

int get_length() {
    if (head == NULL) return 0;
    
    int count = 0;
    struct node* current = head;
    do {
        count++;
        current = current->next;
    } while (current != head);
    
    return count;
}

int main() {
    int choice, data, position, key, total_elements;

    while (1) {
        printf("\n--- CIRCULAR LINKED LIST OPERATIONS ---\n");
        printf("1. Smart Insert (By Position)\n");
        printf("2. Smart Delete (By Position)\n");
        printf("3. Search for an Element\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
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
                printf("Exiting program. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice! Please choose between 1 and 5.\n");
        }
    }
    return 0;
}