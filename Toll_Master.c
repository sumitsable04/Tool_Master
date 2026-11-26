
#include <stdio.h>
#include <string.h>

#define MAX 100
#define WAIT_LIMIT 3

// Vehicle structure
struct Vehicle {
    int id;
    char type;       // S = Small, L = Long
    int passes;      // Remaining passes
};

// Queue state
struct State {
    struct Vehicle q[MAX];
    int count;
    int rounds;
};

// Stack for Undo
struct State history[MAX];
int top = -1;

// Current Queue
struct State current;

// Push previous state into Stack
void push() {
    if (top < MAX - 1) {
        history[++top] = current;
    }
}

// Pop previous state from Stack
void undo() {
    if (top == -1) {
        printf("\nNothing to undo!\n");
        return;
    }

    current = history[top--];
    printf("\nUndo successful! Previous state restored.\n");
}

// Display Queue
void display() {
    int i;

    if (current.count == 0) {
        printf("\nQueue is empty!\n");
        return;
    }

    printf("\n------ VEHICLE QUEUE ------\n");
    printf("ID\tType\tRemaining Passes\n");

    for (i = 0; i < current.count; i++) {
        printf("%d\t%s\t%d\n",
               current.q[i].id,
               current.q[i].type == 'S' ? "Small" : "Long",
               current.q[i].passes);
    }

    printf("---------------------------\n");
}

// Find vehicle position
int findVehicle(int id) {
    int i;

    for (i = 0; i < current.count; i++) {
        if (current.q[i].id == id)
            return i;
    }

    return -1;
}

// Remove vehicle from Queue
void removeVehicle(int index) {
    int i;

    for (i = index; i < current.count - 1; i++) {
        current.q[i] = current.q[i + 1];
    }

    current.count--;
}

// CREATE: Add vehicle
void addVehicle() {
    int id;
    char type;

    if (current.count >= MAX) {
        printf("\nQueue is full!\n");
        return;
    }

    printf("Enter Vehicle ID: ");
    scanf("%d", &id);

    if (findVehicle(id) != -1) {
        printf("Vehicle ID already exists!\n");
        return;
    }

    printf("Enter type (S = Small, L = Long): ");
    scanf(" %c", &type);

    if (type != 'S' && type != 's' &&
        type != 'L' && type != 'l') {
        printf("Invalid vehicle type!\n");
        return;
    }

    push();

    current.q[current.count].id = id;

    if (type == 'S' || type == 's') {
        current.q[current.count].type = 'S';
        current.q[current.count].passes = 1;
    } else {
        current.q[current.count].type = 'L';
        current.q[current.count].passes = 2;
    }

    current.count++;

    printf("\nVehicle added successfully!\n");
}

// READ: Display vehicles
void readVehicles() {
    display();
}

// UPDATE: Update vehicle
void updateVehicle() {
    int id, index;
    char type;

    printf("Enter Vehicle ID to update: ");
    scanf("%d", &id);

    index = findVehicle(id);

    if (index == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    printf("Enter new type (S/L): ");
    scanf(" %c", &type);

    if (type != 'S' && type != 's' &&
        type != 'L' && type != 'l') {
        printf("Invalid type!\n");
        return;
    }

    push();

    if (type == 'S' || type == 's') {
        current.q[index].type = 'S';
        current.q[index].passes = 1;
    } else {
        current.q[index].type = 'L';
        current.q[index].passes = 2;
    }

    printf("\nVehicle updated successfully!\n");
}

// DELETE: Delete vehicle
void deleteVehicle() {
    int id, index;

    printf("Enter Vehicle ID to delete: ");
    scanf("%d", &id);

    index = findVehicle(id);

    if (index == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    push();
    removeVehicle(index);

    printf("\nVehicle deleted successfully!\n");
}

// Count vehicles in waiting area
int waitingCount() {
    int i, count = 0;

    for (i = 0; i < current.count; i++) {
        if (current.q[i].type == 'L' &&
            current.q[i].passes == 1) {
            count++;
        }
    }

    return count;
}

// Process one vehicle
void processOne(int index) {
    int id = current.q[index].id;

    if (current.q[index].type == 'S') {
        printf("Small Vehicle %d passed and exited.\n", id);
        removeVehicle(index);
    } else {
        current.q[index].passes--;

        if (current.q[index].passes == 1) {
            struct Vehicle temp = current.q[index];

            removeVehicle(index);

            current.q[current.count++] = temp;

            printf("Long Vehicle %d completed pass 1.\n", id);
            printf("Moved to waiting area.\n");
        } else {
            printf("Long Vehicle %d completed pass 2 and exited.\n", id);
            removeVehicle(index);
        }
    }
}

// Start Toll Game
void playGame(int level) {
    int id1, id2;
    int p1, p2;
    int small, longv, units;
    int totalRounds;
    int bestRounds;
    int originalCount = current.count;
    int originalUnits = 0;
    int i;

    for (i = 0; i < current.count; i++) {
        if (current.q[i].type == 'S')
            originalUnits++;
        else
            originalUnits += 2;
    }

    bestRounds = (originalUnits + 1) / 2;

    if (current.count == 0) {
        printf("\nAdd vehicles before starting the game!\n");
        return;
    }

    current.rounds = 0;
    top = -1;

    printf("\n================================\n");
    printf("       TOLL MASTER GAME\n");
    printf("================================\n");

    if (level == 1)
        printf("Level 1: Basic Mode\n");
    else if (level == 2)
        printf("Level 2: Strategy Mode\n");
    else
        printf("Level 3: Advanced FIFO Mode\n");

    while (current.count > 0) {

        display();

        printf("\nRound %d | Toll Capacity: 2 Units\n",
               current.rounds + 1);

        printf("Waiting vehicles: %d/%d\n",
               waitingCount(), WAIT_LIMIT);

        printf("\nEnter first Vehicle ID: ");
        scanf("%d", &id1);

        p1 = findVehicle(id1);

        if (p1 == -1) {
            printf("Invalid Vehicle ID!\n");
            continue;
        }

        printf("Enter second Vehicle ID (0 for none): ");
        scanf("%d", &id2);

        p2 = -1;

        if (id2 != 0) {
            p2 = findVehicle(id2);

            if (p2 == -1 || id1 == id2) {
                printf("Invalid second Vehicle ID!\n");
                continue;
            }
        }

        // FIFO validation for Level 3
        if (level == 3) {
            if (p1 != 0) {
                printf("FIFO Rule: Select the front vehicle!\n");
                continue;
            }

            if (p2 != -1 && p2 != 1) {
                printf("FIFO Rule: Select adjacent vehicles!\n");
                continue;
            }
        }

        // Calculate toll units
        small = 0;
        longv = 0;

        if (current.q[p1].type == 'S')
            small++;
        else
            longv++;

        if (p2 != -1) {
            if (current.q[p2].type == 'S')
                small++;
            else
                longv++;
        }

        units = small + (2 * longv);

        // Validate combinations
        if (units > 2 || longv > 1 ||
            (small > 0 && longv > 0)) {
            printf("\nInvalid combination!\n");
            printf("Capacity is 2 units per round.\n");
            continue;
        }

        // Waiting area validation
        if (longv == 1 &&
            current.q[longv == 1 ? p1 : p2].passes == 2 &&
            waitingCount() >= WAIT_LIMIT) {
            printf("Waiting area is full!\n");
            continue;
        }

        // Save state before processing
        push();

        printf("\nProcessing vehicles...\n");

        if (p2 == -1) {
            processOne(p1);
        } else {
            // Both selected vehicles must be small
            if (p1 > p2) {
                int temp = p1;
                p1 = p2;
                p2 = temp;
            }

            printf("Two small vehicles passing together.\n");

            // Remove higher index first
            printf("Small Vehicle %d passed and exited.\n",
                   current.q[p2].id);
            removeVehicle(p2);

            printf("Small Vehicle %d passed and exited.\n",
                   current.q[p1].id);
            removeVehicle(p1);
        }

        current.rounds++;

        printf("\nRound completed successfully!\n");
        printf("Total rounds: %d\n", current.rounds);

        // Undo option
        printf("\n1. Continue\n2. Undo Last Round\n");
        printf("Choose: ");

        int choice;
        scanf("%d", &choice);

        if (choice == 2) {
            undo();
        }
    }

    totalRounds = current.rounds;

    printf("\n================================\n");
    printf("          YOU WON!\n");
    printf("================================\n");

    printf("Total Vehicles: %d\n", originalCount);
    printf("Rounds Used: %d\n", totalRounds);
    printf("Theoretical Best Rounds: %d\n", bestRounds);

    if (totalRounds == bestRounds)
        printf("Excellent! Minimum rounds achieved!\n");
    else if (totalRounds > bestRounds)
        printf("Try again to improve your score!\n");

    printf("All vehicles exited successfully!\n");
}

// Main Menu
int main() {
    int choice, level;

    current.count = 0;
    current.rounds = 0;

    do {
        printf("\n\n========== TOLL MASTER ==========\n");
        printf("1. Add Vehicle (Create)\n");
        printf("2. Display Vehicles (Read)\n");
        printf("3. Update Vehicle\n");
        printf("4. Delete Vehicle\n");
        printf("5. Start Game\n");
        printf("6. Undo Last Game Operation\n");
        printf("7. Exit\n");
        printf("=================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addVehicle();
                break;

            case 2:
                readVehicles();
                break;

            case 3:
                updateVehicle();
                break;

            case 4:
                deleteVehicle();
                break;

            case 5:
                printf("\nSelect Game Level:\n");
                printf("1. Basic Mode\n");
                printf("2. Strategy Mode\n");
                printf("3. Advanced FIFO Mode\n");

                printf("Enter level: ");
                scanf("%d", &level);

                if (level >= 1 && level <= 3)
                    playGame(level);
                else
                    printf("Invalid level!\n");

                break;

            case 6:
                undo();
                break;

            case 7:
                printf("\nThank you for playing Toll Master!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}

