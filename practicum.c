#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book
{
    int ISBN;
    char title[100];
    char author[100];
    int available;   // 1 = Available, 0 = Issued
    struct Book *left, *right;
}Book;

Book* createBook(int isbn, char t[], char a[], int avail)
{
    Book *newBook = (Book*)malloc(sizeof(Book));
    newBook->ISBN = isbn;
    strcpy(newBook->title, t);
    strcpy(newBook->author, a);
    newBook->available = avail;
    newBook->left = newBook->right = NULL;
    return newBook;
}

Book* insert(Book *root, int isbn, char t[], char a[], int avail)
{
    if(root == NULL)
        return createBook(isbn, t, a, avail);

    if(isbn < root->ISBN)
        root->left = insert(root->left, isbn, t, a, avail);

    else if(isbn > root->ISBN)
        root->right = insert(root->right, isbn, t, a, avail);

    else
        printf("Duplicate ISBN not allowed!\n");

    return root;
}

Book* search(Book *root, int isbn)
{
    if(root == NULL || root->ISBN == isbn)
        return root;

    if(isbn < root->ISBN)
        return search(root->left, isbn);

    return search(root->right, isbn);
}

Book* findMin(Book *node)
{
    while(node && node->left != NULL)
        node = node->left;

    return node;
}

Book* deleteBook(Book *root, int isbn)
{
    if(root == NULL)
        return root;

    if(isbn < root->ISBN)
        root->left = deleteBook(root->left, isbn);

    else if(isbn > root->ISBN)
        root->right = deleteBook(root->right, isbn);

    else
    {
        if(root->left == NULL)
        {
            Book *temp = root->right;
            free(root);
            return temp;
        }
        else if(root->right == NULL)
        {
            Book *temp = root->left;
            free(root);
            return temp;
        }

        Book *temp = findMin(root->right);
        root->ISBN = temp->ISBN;
        strcpy(root->title, temp->title);
        strcpy(root->author, temp->author);
        root->available = temp->available;

        root->right = deleteBook(root->right, temp->ISBN);
    }

    return root;
}

void updateAvailability(Book *root, int isbn, int avail)
{
    Book *book = search(root, isbn);

    if(book == NULL)
        printf("Book not found!\n");
    else
    {
        book->available = avail;
        printf("Availability updated successfully!\n");
    }
}

void display(Book *root)
{
    if(root == NULL)
        return;

    display(root->left);

    printf("ISBN: %d | Title: %s | Author: %s | Status: %s\n",
        root->ISBN,
        root->title,
        root->author,
        root->available ? "Available" : "Issued");

    display(root->right);
}

int main()
{
    Book *root = NULL;
    int choice, isbn, avail;
    char title[100], author[100];

    printf("===== Library Book Management System (Using BST) =====\n");

    do
    {
        printf("\n1. Add New Book\n2. Search Book\n3. Update Availability\n4. Delete Book\n5. Display All Books\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();   // remove extra newline

        switch(choice)
        {
            case 1:
                printf("Enter ISBN: ");
                scanf("%d", &isbn);
                getchar();

                printf("Enter Title: ");
                fgets(title, 100, stdin);
                title[strcspn(title, "\n")] = '\0';

                printf("Enter Author: ");
                fgets(author, 100, stdin);
                author[strcspn(author, "\n")] = '\0';

                printf("Is it available? (1-Yes, 0-No): ");
                scanf("%d", &avail);

                root = insert(root, isbn, title, author, avail);
                printf("Book added successfully!\n");

                printf("\n--- Current Library (In-order Traversal) ---\n");
                display(root);
                break;

            case 2:
            {
                printf("Enter ISBN to search: ");
                scanf("%d", &isbn);

                Book *res = search(root, isbn);

                if(res != NULL)
                    printf("Book Found -> Title: %s, Author: %s, Status: %s\n",
                            res->title,
                            res->author,
                            res->available ? "Available" : "Issued");
                else
                    printf("Book not found!\n");
                break;
            }

            case 3:
                printf("Enter ISBN to update: ");
                scanf("%d", &isbn);

                printf("Enter new status (1-Available, 0-Issued): ");
                scanf("%d", &avail);

                updateAvailability(root, isbn, avail);
                break;

            case 4:
                printf("Enter ISBN to delete: ");
                scanf("%d", &isbn);
                root = deleteBook(root, isbn);
                printf("Book deleted successfully!\n");

                printf("\n--- Current Library (In-order Traversal) ---\n");
                display(root);
                break;

            case 5:
                printf("\n--- Library Book Records (In-order Traversal) ---\n");
                display(root);
                break;

            case 6:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 6);

    return 0;
}
