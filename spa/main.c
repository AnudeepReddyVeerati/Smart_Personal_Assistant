#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define SIZE 100
#define MAX_TASKS 100

//  TASK MANAGEMENT 

typedef struct Task {
    char desc[100];
    int priority;
    int completed;  // 0 for incomplete, 1 for completed
    struct Task* next;
} Task;

Task* taskHead = NULL;

void initPriorityQueue() {
    taskHead = NULL;
}

void addTask(const char* desc, int priority) {
    Task* newTask = (Task*)malloc(sizeof(Task));
    strcpy(newTask->desc, desc);
    newTask->priority = priority;
    newTask->completed = 0;  // New tasks are not completed
    newTask->next = NULL;

    if (taskHead == NULL || priority < taskHead->priority) {
        newTask->next = taskHead;
        taskHead = newTask;
    } else {
        Task* temp = taskHead;
        while (temp->next && temp->next->priority <= priority) {
            temp = temp->next;
        }
        newTask->next = temp->next;
        temp->next = newTask;
    }
}

void displayTasks() {
    Task* temp = taskHead;
    int index = 1;
    printf("Current Tasks:\n");
    while (temp) {
        printf("%d. [%s] [%d] %s\n", index++, 
               temp->completed ? "X" : " ", 
               temp->priority, 
               temp->desc);
        temp = temp->next;
    }
}

void markTasksAsCompleted() {
    int tasks[MAX_TASKS];
    int count = 0;
    int taskNum;

    displayTasks();

    printf("Enter task numbers to mark as completed (enter 0 to finish):\n");
    
    while (1) {
        printf("Task number (0 to finish): ");
        scanf("%d", &taskNum);
        getchar(); // consume newline
        
        if (taskNum == 0) break;
        
        if (count < MAX_TASKS) {
            tasks[count++] = taskNum;
        }
    }
    
    // Mark selected tasks as completed
    for (int i = 0; i < count; i++) {
        if (tasks[i] <= 0) continue;
        
        Task* temp = taskHead;
        int index = 1;
        
        while (temp && index < tasks[i]) {
            temp = temp->next;
            index++;
        }
        
        if (temp) {
            temp->completed = 1;
            printf("Task '%s' marked as completed.\n", temp->desc);
        }
    }
}

//  CALENDAR EVENTS 

typedef struct Event {
    char desc[100];
    char time[10];
    struct Event* next;
} Event;

typedef struct DateNode {
    char date[20];
    Event* events;
    struct DateNode* next;
} DateNode;

DateNode* hashTable[SIZE];

int hash(const char* key) {
    int sum = 0;
    for (int i = 0; key[i]; i++) sum += key[i];
    return sum % SIZE;
}

void initHashMap() {
    for (int i = 0; i < SIZE; i++) hashTable[i] = NULL;
}

void addEvent(const char* date, const char* time, const char* eventDesc) {
    int index = hash(date);
    DateNode* curr = hashTable[index];
    while (curr && strcmp(curr->date, date) != 0) curr = curr->next;

    if (!curr) {
        curr = (DateNode*)malloc(sizeof(DateNode));
        strcpy(curr->date, date);
        curr->events = NULL;
        curr->next = hashTable[index];
        hashTable[index] = curr;
    }

    Event* newEvent = (Event*)malloc(sizeof(Event));
    strcpy(newEvent->desc, eventDesc);
    strcpy(newEvent->time, time);
    newEvent->next = curr->events;
    curr->events = newEvent;
}

void displayEvents(const char* date) {
    int index = hash(date);
    DateNode* curr = hashTable[index];

    while (curr && strcmp(curr->date, date) != 0) curr = curr->next;

    if (curr) {
        printf("Events on %s:\n", date);
        Event* e = curr->events;
        int count = 1;
        while (e) {
            printf("%d. %s at %s\n", count++, e->desc, e->time);
            e = e->next;
        }
    } else {
        printf("No events on %s\n", date);
    }
}

// Function to find the next date after adding days to a given date
void getNextDate(const char* currentDate, char* nextDate, int daysToAdd) {
    struct tm date = {0};
    // Parse the date string (format: YYYY-MM-DD)
    sscanf(currentDate, "%d-%d-%d", &date.tm_year, &date.tm_mon, &date.tm_mday);
    date.tm_year -= 1900;  // Years since 1900
    date.tm_mon -= 1;      // Month is 0-based (0-11)
    
    // Convert to time_t
    time_t t = mktime(&date);
    
    // Add days
    t += daysToAdd * 24 * 60 * 60;
    
    // Convert back to tm struct
    struct tm* resultDate = localtime(&t);
    
    // Format to YYYY-MM-DD
    sprintf(nextDate, "%04d-%02d-%02d", resultDate->tm_year + 1900, resultDate->tm_mon + 1, resultDate->tm_mday);
}

// Function to display upcoming events
void displayUpcomingEvents(const char* startDate) {
    printf("Upcoming events starting from %s:\n", startDate);
    
    char currDate[20];
    strcpy(currDate, startDate);
    
    int eventsFound = 0;
    int daysSearched = 0;
    
    // Look ahead up to 30 days to find 3 events
    while (eventsFound < 3 && daysSearched < 30) {
        int index = hash(currDate);
        DateNode* curr = hashTable[index];
        
        // Find the date node
        while (curr && strcmp(curr->date, currDate) != 0) curr = curr->next;
        
        if (curr) {
            Event* e = curr->events;
            while (e && eventsFound < 3) {
                printf("%d. [%s] %s at %s\n", eventsFound + 1, currDate, e->desc, e->time);
                e = e->next;
                eventsFound++;
            }
        }
        
        // Move to next day
        char nextDate[20];
        getNextDate(currDate, nextDate, 1);
        strcpy(currDate, nextDate);
        daysSearched++;
    }
    
    if (eventsFound == 0) {
        printf("No upcoming events found within the next 30 days.\n");
    }
}

// Function to reschedule an event
void rescheduleEvent() {
    char date[20];
    int eventNumber, eventCount = 0;
    
    printf("Enter date of the event to reschedule (YYYY-MM-DD): ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = 0;
    
    // Display events for the selected date
    int index = hash(date);
    DateNode* dateNode = hashTable[index];
    while (dateNode && strcmp(dateNode->date, date) != 0) dateNode = dateNode->next;
    
    if (!dateNode || !dateNode->events) {
        printf("No events found for the selected date.\n");
        return;
    }
    
    // Display events and number them
    printf("Events on %s:\n", date);
    Event* e = dateNode->events;
    Event* events[100]; // Array to store pointers to events
    
    while (e) {
        eventCount++;
        printf("%d. %s at %s\n", eventCount, e->desc, e->time);
        events[eventCount-1] = e; // Store pointer to event
        e = e->next;
    }
    
    // Get event to reschedule
    printf("Select event number to reschedule (1-%d): ", eventCount);
    scanf("%d", &eventNumber);
    getchar(); // Consume newline
    
    if (eventNumber < 1 || eventNumber > eventCount) {
        printf("Invalid event number.\n");
        return;
    }
    
    // Get new date and time
    char newDate[20], newTime[10];
    printf("Enter new date (YYYY-MM-DD): ");
    fgets(newDate, sizeof(newDate), stdin);
    newDate[strcspn(newDate, "\n")] = 0;
    
    printf("Enter new time (HH:MM): ");
    fgets(newTime, sizeof(newTime), stdin);
    newTime[strcspn(newTime, "\n")] = 0;
    
    // Create new event with the same description but new date and time
    Event* selectedEvent = events[eventNumber-1];
    
    // Add the event to the new date
    addEvent(newDate, newTime, selectedEvent->desc);
    printf("Event rescheduled to %s at %s\n", newDate, newTime);
    
    // Remove the event from the old date (simplified - just mark it)
    strcpy(selectedEvent->desc, "[RESCHEDULED] ");
    strcat(selectedEvent->desc, selectedEvent->desc);
}

// CONTACT MANAGEMENT 
typedef struct Contact {
    char name[100];
    char phone[20];
    char email[100];
    struct Contact* left;
    struct Contact* right;
} Contact;

Contact* contactRoot = NULL;

void initContactTree() {
    contactRoot = NULL;
}

Contact* createNode(const char* name, const char* phone, const char* email) {
    Contact* node = (Contact*)malloc(sizeof(Contact));
    strcpy(node->name, name);
    strcpy(node->phone, phone);
    strcpy(node->email, email);
    node->left = node->right = NULL;
    return node;
}

Contact* insert(Contact* node, const char* name, const char* phone, const char* email) {
    if (!node) return createNode(name, phone, email);
    if (strcmp(name, node->name) < 0)
        node->left = insert(node->left, name, phone, email);
    else
        node->right = insert(node->right, name, phone, email);
    return node;
}

void insertContact(const char* name, const char* phone, const char* email) {
    contactRoot = insert(contactRoot, name, phone, email);
}

void inorder(Contact* node) {
    if (!node) return;
    inorder(node->left);
    printf(" - Name : %s\n", node->name);
    printf("   Phone: %s\n", node->phone);
    printf("   Email: %s\n", node->email);
    printf("------------------------------------------------------\n");
    inorder(node->right);
}

void inorderContacts() {
    printf("Contacts:\n");
    inorder(contactRoot);
}

// Function to search for a contact by name
Contact* searchContactByName(Contact* root, const char* name) {
    if (!root) return NULL;
    
    int cmp = strcmp(name, root->name);
    
    if (cmp == 0) return root;
    if (cmp < 0) return searchContactByName(root->left, name);
    return searchContactByName(root->right, name);
}

void findContact() {
    char searchName[100];
    printf("Enter name to search for: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = 0;
    
    Contact* result = searchContactByName(contactRoot, searchName);
    
    if (result) {
        printf("Contact found:\n");
        printf(" - Name : %s\n", result->name);
        printf("   Phone: %s\n", result->phone);
        printf("   Email: %s\n", result->email);
    } else {
        printf("No contact found with name '%s'\n", searchName);
    }
}

// Function for partial name search
void searchContacts() {
    char searchTerm[100];
    printf("Enter name (or part of name) to search: ");
    fgets(searchTerm, sizeof(searchTerm), stdin);
    searchTerm[strcspn(searchTerm, "\n")] = 0;
    
    // Convert search term to lowercase for case-insensitive search
    for (int i = 0; searchTerm[i]; i++) {
        searchTerm[i] = tolower(searchTerm[i]);
    }
    
    int found = 0;
    
    // Helper function to search the tree
    void searchInTree(Contact* node) {
        if (!node) return;
        
        // Search left subtree
        searchInTree(node->left);
        
        // Check current node
        char nameLower[100];
        strcpy(nameLower, node->name);
        for (int i = 0; nameLower[i]; i++) {
            nameLower[i] = tolower(nameLower[i]);
        }
        
        if (strstr(nameLower, searchTerm)) {
            if (!found) {
                printf("Matching contacts:\n");
                found = 1;
            }
            printf(" - Name : %s\n", node->name);
            printf("   Phone: %s\n", node->phone);
            printf("   Email: %s\n", node->email);
            printf("------------------------------------------------------\n");
        }
        
        // Search right subtree
        searchInTree(node->right);
    }
    
    searchInTree(contactRoot);
    
    if (!found) {
        printf("No contacts found matching '%s'\n", searchTerm);
    }
}

//  TIMER REMINDERS 

void showReminderPopup(const char* message) {
#ifdef _WIN32
    MessageBox(NULL, message, "Reminder", MB_OK | MB_ICONINFORMATION);
#else
    printf("[Reminder] %s\n", message);
#endif
}

void checkReminders() {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    char today[20];
    char currentTime[10];

    sprintf(today, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
    sprintf(currentTime, "%02d:%02d", tm.tm_hour, tm.tm_min);

    int index = hash(today);
    DateNode* curr = hashTable[index];
    while (curr && strcmp(curr->date, today) != 0) curr = curr->next;

    if (curr) {
        Event* e = curr->events;
        while (e) {
            if (strcmp(e->time, currentTime) == 0) {
                char msg[200];
                sprintf(msg, "%s now (%s)!", e->desc, e->time);
                showReminderPopup(msg);
            }
            e = e->next;
        }
    }
}

// Get greeting based on time
const char* getGreeting(int hour) {
    if (hour >= 5 && hour < 12) {
        return "Good morning";
    } else if (hour >= 12 && hour < 18) {
        return "Good afternoon";
    } else {
        return "Good evening";
    }
}

// -------------------- MAIN FUNCTION --------------------

int main() {
    int choice;
    char desc[100], date[20], timeStr[10], name[100], phone[20], email[100], user[100];
    
    // Initialize data structures
    initPriorityQueue();
    initHashMap();
    initContactTree();
    
    printf("Enter the User name: ");
    fgets(user, sizeof(user), stdin);
    user[strcspn(user, "\n")] = 0;
    
    // Get current time for greeting
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    const char* greeting = getGreeting(tm.tm_hour);
    
    printf("\n%s, %s!\n", greeting, user);
    printf("Welcome to Smart Personal Assistant (SPA)!\n\n");
    
    while (1) {
        checkReminders();

        printf("\nMenu:\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Mark Tasks as Completed\n");
        printf("4. Add Event\n");
        printf("5. View Events for a Date\n");
        printf("6. View Upcoming Events\n");
        printf("7. Reschedule Event\n");
        printf("8. Add Contact\n");
        printf("9. View All Contacts\n");
        printf("10. Search Contact\n");
        printf("11. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter task description: ");
                fgets(desc, sizeof(desc), stdin);
                desc[strcspn(desc, "\n")] = 0;
                printf("Enter priority (1 = High, 3 = Low): ");
                int p;
                scanf("%d", &p);
                getchar();
                addTask(desc, p);
                break;
            case 2:
                displayTasks();
                break;
            case 3:
                markTasksAsCompleted();
                break;
            case 4:
                printf("Enter date (YYYY-MM-DD): ");
                fgets(date, sizeof(date), stdin);
                date[strcspn(date, "\n")] = 0;
                printf("Enter time (HH:MM): ");
                fgets(timeStr, sizeof(timeStr), stdin);
                timeStr[strcspn(timeStr, "\n")] = 0;
                printf("Enter event description: ");
                fgets(desc, sizeof(desc), stdin);
                desc[strcspn(desc, "\n")] = 0;
                addEvent(date, timeStr, desc);
                break;
            case 5:
                printf("Enter date (YYYY-MM-DD): ");
                fgets(date, sizeof(date), stdin);
                date[strcspn(date, "\n")] = 0;
                displayEvents(date);
                break;
            case 6:
                printf("Enter today's date (YYYY-MM-DD): ");
                fgets(date, sizeof(date), stdin);
                date[strcspn(date, "\n")] = 0;
                displayUpcomingEvents(date);
                break;
            case 7:
                rescheduleEvent();
                break;
            case 8:
                printf("Enter contact name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                printf("Enter phone number: ");
                fgets(phone, sizeof(phone), stdin);
                phone[strcspn(phone, "\n")] = 0;

                printf("Enter email address: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0;

                insertContact(name, phone, email);
                break;
            case 9:
                inorderContacts();
                break;
            case 10:
                searchContacts();
                break;
            case 11:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}