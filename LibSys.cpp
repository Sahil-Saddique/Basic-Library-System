#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

#define MAX_USERS 100
#define MAX_BOOKS 100
#define MAX_BORROWED 10

typedef struct {
    char username[50];
    char password[50];
    int credits;
    char borrowed[MAX_BORROWED][100];
    int borrowedCount;
} User;

typedef struct {
    char title[100];
    char catalog[50];
    char content[100000];  
    char testQ[5][200];
    char options[5][4][100]; 
    int correctOption[5];
} Book;

User users[MAX_USERS];
Book books[MAX_BOOKS];
int userCount = 0, bookCount = 0;

// ===== Function Prototypes =====
void signup();
int login();
void adminPanel();
void userPanel(int userIndex);
void addBook();
void borrowBook(int userIndex);
void returnBook(int userIndex);
void saveUsers();
void saveBooks();
void loadUsers();
void loadBooks();
int isValidUsername(const char *username);
int isValidPassword(const char *password);
void inputPassword(char *password);

// ===== Main =====
int main() {
    loadUsers();
    loadBooks();

    int choice;
    while (1) {
        printf("\n===== Library System =====\n");
        printf("1. Signup\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            signup();
        } else if (choice == 2) {
            int userIndex = login();
            if (userIndex == -1) {
                printf("Invalid login.\n");
            } else if (strcmp(users[userIndex].username, "admin") == 0) {
                adminPanel();
            } else {
                userPanel(userIndex);
            }
        } else if (choice == 3) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}

int isValidUsername(const char *username) {
    for (int i = 0; username[i] != '\0'; i++) {
        char c = username[i];
        if ( (c >= 'a' && c <= 'z') ||
             (c >= 'A' && c <= 'Z') ||
             (c >= '0' && c <= '9') ||
             c == '_' || c == '/' || c == '#' || c == '@') {
            continue;
        } else {
            return 0; // invalid char
        }
    }
    return 1;
}

void inputPassword(char *password) {
    int i = 0;
    char ch;
    while (1) {
        ch = getch(); // input without echo
        if (ch == 13) { // Enter
            password[i] = '\0';
            break;
        } else if (ch == 8 && i > 0) { // Backspace
            i--;
            printf("\b \b");
        } else {
            password[i++] = ch;
            printf("*"); // show *
        }
    }
    printf("\n");
}

// ===== File Save/Load Functions =====
void saveUsers() {
    FILE *f = fopen("users.dat", "wb");
    if (!f) return;
    fwrite(&userCount, sizeof(int), 1, f);
    fwrite(users, sizeof(User), userCount, f);
    fclose(f);
}

void loadUsers() {
    FILE *f = fopen("users.dat", "rb");
    if (!f) return;
    fread(&userCount, sizeof(int), 1, f);
    fread(users, sizeof(User), userCount, f);
    fclose(f);
}

void saveBooks() {
    FILE *f = fopen("books.dat", "wb");
    if (!f) return;
    fwrite(&bookCount, sizeof(int), 1, f);
    fwrite(books, sizeof(Book), bookCount, f);
    fclose(f);
}

void loadBooks() {
    FILE *f = fopen("books.dat", "rb");
    if (!f) return;
    fread(&bookCount, sizeof(int), 1, f);
    fread(books, sizeof(Book), bookCount, f);
    fclose(f);
}

// ===== Signup =====
void signup() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached.\n");
        return;
    }

    char username[50], password[50];

    // ? Username validation loop
    while (1) {
        printf("Enter username: ");
        scanf(" %[^\n]", username);

        if (!isValidUsername(username)) {
            printf("Invalid username! Only letters, digits and _ / # @ allowed.\n");
            continue;
        }

        int exists = 0;
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].username, username) == 0) {
                exists = 1;
                break;
            }
        }
        if (exists) {
            printf("User already exists.\n");
            return;
        }
        break;
    }

    // ? Password validation loop
    while (1) {
        printf("Enter password: ");
        inputPassword(password);

        if (!isValidPassword(password)) {
            printf("? Invalid password! It must contain at least:\n");
            printf("   - 1 lowercase letter\n");
            printf("   - 1 uppercase letter\n");
            printf("   - 1 special character (\\ _ * @ #)\n");
            continue; // phir se input maangega
        }
        break;
    }

    // ? Save user
    strcpy(users[userCount].username, username);
    strcpy(users[userCount].password, password);
    users[userCount].credits = 100;
    users[userCount].borrowedCount = 0;
    userCount++;

    saveUsers();

    printf("Signup successful ? You have 100 credits.\n");
}

int isValidPassword(const char *password) {
    int hasLower = 0, hasUpper = 0, hasSpecial = 0;
    char specials[] = "\\_*@#";  // allowed special chars

    for (int i = 0; password[i] != '\0'; i++) {
        char c = password[i];
        if (c >= 'a' && c <= 'z') hasLower = 1;
        else if (c >= 'A' && c <= 'Z') hasUpper = 1;
        else {
            // check special
            for (int j = 0; specials[j] != '\0'; j++) {
                if (c == specials[j]) {
                    hasSpecial = 1;
                    break;
                }
            }
        }
    }

    return (hasLower && hasUpper && hasSpecial);
}

// ===== Login =====
int login() {
    char username[50], password[50];
    printf("Enter username: ");
    scanf(" %[^\n]", username);

    printf("Enter password: ");
    inputPassword(password);

    if (strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) {
        strcpy(users[userCount].username, "admin");
        strcpy(users[userCount].password, "admin123");
        return userCount; // admin index
    }

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            return i;
        }
    }

    printf("Invalid login. Do you want to signup? (y/n): ");
    char ch;
    scanf(" %c", &ch);
    if (ch == 'y' || ch == 'Y') {
        signup();
    }
    return -1;
}

// ===== Admin Panel =====
void adminPanel() {
    int choice;
    while (1) {
        printf("\n===== Admin Panel =====\n");
        printf("1. Add Book\n");
        printf("2. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            addBook();
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }
}

// ===== Add Book (with category selection + MCQ) =====
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Book limit reached.\n");
        return;
    }

    Book b;

    // Show existing categories
    char categories[50][50];
    int categoryCount = 0;
    for (int i = 0; i < bookCount; i++) {
        int exists = 0;
        for (int j = 0; j < categoryCount; j++) {
            if (strcmp(categories[j], books[i].catalog) == 0) {
                exists = 1;
                break;
            }
        } if (!exists) {
            strcpy(categories[categoryCount++], books[i].catalog);
        }
    }

    int choice;
    if (categoryCount > 0) {
        printf("\nDo you want to add this book in existing category?\n");
        for (int i = 0; i < categoryCount; i++) {
            printf("%d. %s\n", i + 1, categories[i]);
        }
        printf("0. Create new category\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Enter new category: ");
            scanf(" %[^\n]", b.catalog);
        } else if (choice > 0 && choice <= categoryCount) {
            strcpy(b.catalog, categories[choice - 1]);
        } else {
            printf("Invalid choice.\n");
            return;
        }
    } else {
        printf("No categories exist. Enter new category: ");
        scanf(" %[^\n]", b.catalog);
    }

    printf("Enter book title: ");
    scanf(" %[^\n]", b.title);

    getchar(); // clear buffer
    printf("Enter book content (type 'END' on a new line to finish):\n");
    b.content[0] = '\0';
    char line[200];
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "END", 3) == 0) {
            break;
        }
        strcat(b.content, line);
    }

	for (int q = 0; q < 5; q++) {
	    printf("Enter test question %d: ", q + 1);
	    scanf(" %[^\n]", b.testQ[q]);
	
	    for (int i = 0; i < 4; i++) {
	        printf("Enter option %d for Q%d: ", i + 1, q + 1);
	        scanf(" %[^\n]", b.options[q][i]);
	    }
	
	    printf("Enter correct option number (1-4) for Q%d: ", q + 1);
	    scanf("%d", &b.correctOption[q]);
	}

    books[bookCount++] = b;
    saveBooks();

    printf("Book added successfully.\n");
}

// ===== User Panel =====
void userPanel(int userIndex) {
    int choice;
    while (1) {
        printf("\n===== User Panel (%s) =====\n", users[userIndex].username);
        printf("Credits: %d\n", users[userIndex].credits);
        printf("1. Borrow Book\n");
        printf("2. Return Book\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            borrowBook(userIndex);
        } else if (choice == 2) {
            returnBook(userIndex);
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }
}

// ===== Borrow Book (select category by number) =====
void borrowBook(int userIndex) {
    if (users[userIndex].borrowedCount >= MAX_BORROWED) {
        printf("You cannot borrow more books.\n");
        return;
    }

    printf("\nAvailable Categories:\n");
    char shown[50][50];
    int shownCount = 0;

    for (int i = 0; i < bookCount; i++) {
        int alreadyShown = 0;
        for (int j = 0; j < shownCount; j++) {
            if (strcmp(shown[j], books[i].catalog) == 0) {
                alreadyShown = 1;
                break;
            }
        }
        if (!alreadyShown) {
            printf("%d. %s\n", shownCount + 1, books[i].catalog);
            strcpy(shown[shownCount++], books[i].catalog);
        }
    }

    if (shownCount == 0) {
        printf("No categories available.\n");
        return;
    }

    int catChoice;
    printf("Choose category number: ");
    scanf("%d", &catChoice);

    if (catChoice < 1 || catChoice > shownCount) {
        printf("Invalid category choice.\n");
        return;
    }

    char chosenCatalog[50];
    strcpy(chosenCatalog, shown[catChoice - 1]);

    printf("\nBooks in %s:\n", chosenCatalog);
    int list[50], listCount = 0;
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i].catalog, chosenCatalog) == 0) {
            printf("%d. %s\n", listCount + 1, books[i].title);
            list[listCount++] = i;
        }
    }

    if (listCount == 0) {
        printf("No books in this category.\n");
        return;
    }

    int choice;
    printf("Choose book number: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > listCount) {
        printf("Invalid choice.\n");
        return;
    }

    int bookIndex = list[choice - 1];
    strcpy(users[userIndex].borrowed[users[userIndex].borrowedCount++],
           books[bookIndex].title);
    users[userIndex].credits -= 10;

    saveUsers();

    printf("\nBook Content:\n%s\n", books[bookIndex].content);
    printf("-10 credits deducted.\n");
}

// ===== Return Book (with MCQ) =====
void returnBook(int userIndex) {
    if (users[userIndex].borrowedCount == 0) {
        printf("You have no borrowed books.\n");
        return;
    }

    printf("\nYour Borrowed Books:\n");
    for (int i = 0; i < users[userIndex].borrowedCount; i++) {
        printf("%d. %s\n", i + 1, users[userIndex].borrowed[i]);
    }

    int choice;
    printf("Choose book number to return: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > users[userIndex].borrowedCount) {
        printf("Invalid choice.\n");
        return;
    }

    char *bookTitle = users[userIndex].borrowed[choice - 1];
    int bookIndex = -1;
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i].title, bookTitle) == 0) {
            bookIndex = i;
            break;
        }
    }

    if (bookIndex == -1) {
        printf("Book not found.\n");
        return;
    }

    int score = 0, ans;
    for (int q = 0; q < 5; q++) {
        printf("\nQ%d: %s\n", q + 1, books[bookIndex].testQ[q]);
        for (int i = 0; i < 4; i++) {
            printf("%d. %s\n", i + 1, books[bookIndex].options[q][i]);
        }
        printf("> ");
        scanf("%d", &ans);

        if (ans == books[bookIndex].correctOption[q]) {
            score++;
        }
    }

    // ==== Credit Calculation ====
    if (score == 5) {
        users[userIndex].credits += 15;
        printf("\nExcellent! All correct. +15 credits.\n");
    } else if (score == 4) {
        users[userIndex].credits += 10;
        printf("\nGood! 4 correct. +10 credits.\n");
    } else if (score == 3) {
        users[userIndex].credits += 5;
        printf("\nFair! 3 correct. +5 credits.\n");
    } else {
        printf("\nLess than 50%% correct. No credits restored.\n");
    }

    // Remove book from borrowed list
    for (int i = choice - 1; i < users[userIndex].borrowedCount - 1; i++) {
        strcpy(users[userIndex].borrowed[i], users[userIndex].borrowed[i + 1]);
    }
    users[userIndex].borrowedCount--;

    saveUsers();
    printf("Book returned successfully.\n");

}
