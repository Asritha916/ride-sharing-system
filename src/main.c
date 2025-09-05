#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OWNER_CSV "owner.csv"
#define COMMUTER_CSV "commuter.csv"
#define BUFFER_SIZE 1024

typedef struct {
    char name[50];
    char email[50];
    char vehicle_number[20];
    char vehicle_type[10];
    char start_location[50];
    char end_location[50];
    float price_per_km;
    int num_km;
    int num_prev_rides;
    char prev_rides[10][3][50];  // 10 previous rides with start, end, cost
} Owner;

typedef struct {
    char name[50];
    int num_prev_rides;
    char prev_rides[10][3][50];  // 10 previous rides with start, end, cost
} Commuter;

void displayOwnerMenu(Owner *owner);
void displayCommuterMenu(Commuter *commuter);

int findOwner(char *name, Owner *owner);
int findCommuter(char *name, Commuter *commuter);

void seeOwnerDetails(Owner *owner);
void seePreviousOwnerRides(Owner *owner);
void seeTotalAmountEarned(Owner *owner);

void seePreviousCommuterRides(Commuter *commuter);
float seeTotalAmountSpent(Commuter *commuter);
void chooseNewRide(char *commuterName, char *startLocation, char *endLocation);

void modifyOwnerDetails(Owner *owner);

int main() {
    int choice;
    while (1) {
        printf("Menu:\n");
        printf("1. Owner\n");
        printf("2. Commuter\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 3) {
            break;
        }

        char name[50];
        switch (choice) {
            case 1: {
                Owner owner;
                printf("Enter owner name: ");
                scanf("%s", name);

                if (findOwner(name, &owner)) {
                    displayOwnerMenu(&owner);
                } else {
                    printf("Owner not found.\n");
                }
                break;
            }
            case 2: {
                Commuter commuter;
                printf("Enter commuter name: ");
                scanf("%s", name);

                if (findCommuter(name, &commuter)) {
                    displayCommuterMenu(&commuter);
                } else {
                    printf("Commuter not found.\n");
                }
                break;
            }
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void displayOwnerMenu(Owner *owner) {
    int choice;
    while (1) {
        printf("Owner Menu:\n");
        printf("1. See Details\n");
        printf("2. See Previous Rides\n");
        printf("3. See Total Amount Earned\n");
        printf("4. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                seeOwnerDetails(owner);
                break;
            case 2:
                seePreviousOwnerRides(owner);
                break;
            case 3:
                seeTotalAmountEarned(owner);
                break;
            case 4:
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

void displayCommuterMenu(Commuter *commuter) {
    int choice;
    while (1) {
        printf("Commuter Menu:\n");
        printf("1. Choose New Ride / Search for Ride\n");
        printf("2. See Previous Rides\n");
        printf("3. See Total Amount Spent\n");
        printf("4. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char startLocation[50], endLocation[50];
                printf("Enter start location: ");
                scanf("%s", startLocation);
                printf("Enter end location: ");
                scanf("%s", endLocation);
                chooseNewRide(commuter->name, startLocation, endLocation);
                break;
            }
            case 2:
                seePreviousCommuterRides(commuter);
                break;
            case 3: {
                float totalSpent = seeTotalAmountSpent(commuter);
                printf("Total amount spent by %s: %.2f\n", commuter->name, totalSpent);
                break;
            }
            case 4:
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int findOwner(char *name, Owner *owner) {
    FILE *file = fopen(OWNER_CSV, "r");
    if (!file) {
        perror("Unable to open owner file");
        return 0;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, ",");
        if (strcmp(token, name) == 0) {
            strcpy(owner->name, token);
            strcpy(owner->email, strtok(NULL, ","));
            strcpy(owner->vehicle_number, strtok(NULL, ","));
            strcpy(owner->vehicle_type, strtok(NULL, ","));
            strcpy(owner->start_location, strtok(NULL, ","));
            strcpy(owner->end_location, strtok(NULL, ","));
            owner->price_per_km = atof(strtok(NULL, ","));
            owner->num_km = atoi(strtok(NULL, ","));
            owner->num_prev_rides = atoi(strtok(NULL, ","));

            for (int i = 0; i < owner->num_prev_rides; i++) {
                strcpy(owner->prev_rides[i][0], strtok(NULL, ","));
                strcpy(owner->prev_rides[i][1], strtok(NULL, ","));
                strcpy(owner->prev_rides[i][2], strtok(NULL, ","));
            }
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

int findCommuter(char *name, Commuter *commuter) {
    FILE *file = fopen(COMMUTER_CSV, "r");
    if (!file) {
        perror("Unable to open commuter file");
        return 0;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, ",");
        if (strcmp(token, name) == 0) {
            strcpy(commuter->name, token);
            commuter->num_prev_rides = atoi(strtok(NULL, ","));

            for (int i = 0; i < commuter->num_prev_rides; i++) {
                strcpy(commuter->prev_rides[i][0], strtok(NULL, ","));
                strcpy(commuter->prev_rides[i][1], strtok(NULL, ","));
                strcpy(commuter->prev_rides[i][2], strtok(NULL, ","));
            }
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

void seeOwnerDetails(Owner *owner) {
    printf("Owner Details:\n");
    printf("Name: %s\n", owner->name);
    printf("Email: %s\n", owner->email);
    printf("Vehicle Number: %s\n", owner->vehicle_number);
    printf("Vehicle Type: %s\n", owner->vehicle_type);
    printf("Start Location: %s\n", owner->start_location);
    printf("End Location: %s\n", owner->end_location);
    printf("Price per KM: %.2f\n", owner->price_per_km);
    printf("Number of KM: %d\n", owner->num_km);
    printf("Number of Previous Rides: %d\n", owner->num_prev_rides);

    for (int i = 0; i < owner->num_prev_rides; i++) {
        printf("Previous Ride %d: Start - %s, End - %s, Cost - %s\n",
               i + 1, owner->prev_rides[i][0], owner->prev_rides[i][1], owner->prev_rides[i][2]);
    }

    int choice;
    printf("Do you want to modify details? (1 for Yes, 0 for No): ");
    scanf("%d", &choice);
    if (choice == 1) {
        modifyOwnerDetails(owner);
    }
}

void modifyOwnerDetails(Owner *owner) {
    int choice;
    printf("Modify Details:\n");
    printf("1. Email\n");
    printf("2. Vehicle Number\n");
    printf("3. Vehicle Type\n");
    printf("4. Start Location\n");
    printf("5. End Location\n");
    printf("6. Price per KM\n");
    printf("7. Number of KM\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    FILE *file = fopen(OWNER_CSV, "r+");
    if (!file) {
        perror("Unable to open owner file");
        return;
    }

    char buffer[BUFFER_SIZE];
    long pos;
    while (fgets(buffer, sizeof(buffer), file)) {
        pos = ftell(file);
        char *token = strtok(buffer, ",");
        if (strcmp(token, owner->name) == 0) {
            fseek(file, pos - strlen(buffer) - 1, SEEK_SET);
            switch (choice) {
                case 1:
                    printf("Enter new email: ");
                    scanf("%s", owner->email);
                    break;
                case 2:
                    printf("Enter new vehicle number: ");
                    scanf("%s", owner->vehicle_number);
                    break;
                case 3:
                    printf("Enter new vehicle type: ");
                    scanf("%s", owner->vehicle_type);
                    break;
                case 4:
                    printf("Enter new start location: ");
                    scanf("%s", owner->start_location);
                    break;
                case 5:
                    printf("Enter new end location: ");
                    scanf("%s", owner->end_location);
                    break;
                case 6:
                    printf("Enter new price per KM: ");
                    scanf("%f", &owner->price_per_km);
                    break;
                case 7:
                    printf("Enter new number of KM: ");
                    scanf("%d", &owner->num_km);
                    break;
                default:
                    printf("Invalid choice. Please try again.\n");
                    fclose(file);
                    return;
            }

            fprintf(file, "%s,%s,%s,%s,%s,%s,%.2f,%d,%d",
                    owner->name, owner->email, owner->vehicle_number, owner->vehicle_type,
                    owner->start_location, owner->end_location, owner->price_per_km,
                    owner->num_km, owner->num_prev_rides);

            for (int i = 0; i < owner->num_prev_rides; i++) {
                fprintf(file, ",%s,%s,%s",
                        owner->prev_rides[i][0], owner->prev_rides[i][1], owner->prev_rides[i][2]);
            }
            fprintf(file, "\n");
            break;
        }
    }

    fclose(file);
    printf("Details updated successfully.\n");
}

void seePreviousOwnerRides(Owner *owner) {
    printf("Previous Rides for %s:\n", owner->name);
    for (int i = 0; i < owner->num_prev_rides; i++) {
        printf("Ride %d: Start - %s, End - %s, Cost - %s\n",
               i + 1, owner->prev_rides[i][0], owner->prev_rides[i][1], owner->prev_rides[i][2]);
    }
}

void seeTotalAmountEarned(Owner *owner) {
    float totalEarned = 0.0;
    for (int i = 0; i < owner->num_prev_rides; i++) {
        totalEarned += atof(owner->prev_rides[i][2]);
    }
    printf("Total amount earned by %s: %.2f\n", owner->name, totalEarned);
}

void seePreviousCommuterRides(Commuter *commuter) {
    printf("Previous Rides for %s:\n", commuter->name);
    for (int i = 0; i < commuter->num_prev_rides; i++) {
        printf("Ride %d: Start - %s, End - %s, Cost - %s\n",
               i + 1, commuter->prev_rides[i][0], commuter->prev_rides[i][1], commuter->prev_rides[i][2]);
    }
}

float seeTotalAmountSpent(Commuter *commuter) {
    float totalSpent = 0.0;
    for (int i = 0; i < commuter->num_prev_rides; i++) {
        totalSpent += atof(commuter->prev_rides[i][2]);
    }
    return totalSpent;
}

void chooseNewRide(char *commuterName, char *startLocation, char *endLocation) {
    FILE *file = fopen(OWNER_CSV, "r");
    if (!file) {
        perror("Unable to open owner file");
        return;
    }

    char buffer[BUFFER_SIZE];
    int found = 0;
    int choice_num = 1; // Serial number for choices
    Owner availableOwners[100]; // Assuming a maximum of 100 owners
    int numAvailableOwners = 0;

    printf("Available Rides:\n");
    while (fgets(buffer, sizeof(buffer), file)) {
        Owner owner;
        char *token = strtok(buffer, ",");
        strcpy(owner.name, token);
        strcpy(owner.email, strtok(NULL, ","));
        strcpy(owner.vehicle_number, strtok(NULL, ","));
        strcpy(owner.vehicle_type, strtok(NULL, ","));
        strcpy(owner.start_location, strtok(NULL, ","));
        strcpy(owner.end_location, strtok(NULL, ","));
        owner.price_per_km = atof(strtok(NULL, ","));
        owner.num_km = atoi(strtok(NULL, ","));
        owner.num_prev_rides = atoi(strtok(NULL, ","));

        for (int i = 0; i < owner.num_prev_rides; i++) {
            strcpy(owner.prev_rides[i][0], strtok(NULL, ","));
            strcpy(owner.prev_rides[i][1], strtok(NULL, ","));
            strcpy(owner.prev_rides[i][2], strtok(NULL, ","));
        }

        if (strcmp(startLocation, owner.start_location) == 0 && strcmp(endLocation, owner.end_location) == 0) {
            printf("%d. Owner: %s, Start Location: %s, End Location: %s, Vehicle Type: %s, Cost: %.2f per km\n",
                   choice_num, owner.name, owner.start_location, owner.end_location, owner.vehicle_type, owner.price_per_km);
            availableOwners[numAvailableOwners++] = owner; // Store available owners
            found = 1;
            choice_num++;
        }
    }

    fclose(file); // Close the file before continuing

    if (!found) {
        printf("No rides found for the specified route.\n");
        return;
    }

    // Prompt for owner choice
    printf("Enter the serial number of the owner to choose the ride: ");
    int ownerChoice;
    scanf("%d", &ownerChoice);

    if (ownerChoice < 1 || ownerChoice > numAvailableOwners) {
        printf("Invalid choice.\n");
        return;
    }

    Owner selectedOwner = availableOwners[ownerChoice - 1];

    // Calculate the cost
    float cost = selectedOwner.price_per_km * selectedOwner.num_km;

    // Update owner's previous rides
    if (selectedOwner.num_prev_rides < 10) {
        selectedOwner.num_prev_rides++;
    } else {
        // Shift the rides if the array is full
        for (int i = 0; i < 9; i++) {
            strcpy(selectedOwner.prev_rides[i][0], selectedOwner.prev_rides[i + 1][0]);
            strcpy(selectedOwner.prev_rides[i][1], selectedOwner.prev_rides[i + 1][1]);
            strcpy(selectedOwner.prev_rides[i][2], selectedOwner.prev_rides[i + 1][2]);
        }
    }

    strcpy(selectedOwner.prev_rides[selectedOwner.num_prev_rides - 1][0], startLocation);
    strcpy(selectedOwner.prev_rides[selectedOwner.num_prev_rides - 1][1], endLocation);
    sprintf(selectedOwner.prev_rides[selectedOwner.num_prev_rides - 1][2], "%.2f", cost);

    // Update commuter's previous rides
    Commuter commuter;
    if (!findCommuter(commuterName, &commuter)) {
        printf("Commuter not found.\n");
        return;
    }

    if (commuter.num_prev_rides < 10) {
        commuter.num_prev_rides++;
    } else {
        // Shift the rides if the array is full
        for (int i = 0; i < 9; i++) {
            strcpy(commuter.prev_rides[i][0], commuter.prev_rides[i + 1][0]);
            strcpy(commuter.prev_rides[i][1], commuter.prev_rides[i + 1][1]);
            strcpy(commuter.prev_rides[i][2], commuter.prev_rides[i + 1][2]);
        }
    }

    strcpy(commuter.prev_rides[commuter.num_prev_rides - 1][0], startLocation);
    strcpy(commuter.prev_rides[commuter.num_prev_rides - 1][1], endLocation);
    sprintf(commuter.prev_rides[commuter.num_prev_rides - 1][2], "%.2f", cost);

    // Rewrite the updated owner data to the CSV
    file = fopen(OWNER_CSV, "r+");
    if (!file) {
        perror("Unable to open owner file");
        return;
    }

    FILE *tempFile = fopen("temp_owner.csv", "w");
    if (!tempFile) {
        perror("Unable to open temporary file");
        fclose(file);
        return;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        Owner owner;
        char *token = strtok(buffer, ",");
        strcpy(owner.name, token);
        strcpy(owner.email, strtok(NULL, ","));
        strcpy(owner.vehicle_number, strtok(NULL, ","));
        strcpy(owner.vehicle_type, strtok(NULL, ","));
        strcpy(owner.start_location, strtok(NULL, ","));
        strcpy(owner.end_location, strtok(NULL, ","));
        owner.price_per_km = atof(strtok(NULL, ","));
        owner.num_km = atoi(strtok(NULL, ","));
        owner.num_prev_rides = atoi(strtok(NULL, ","));

        if (strcmp(owner.name, selectedOwner.name) == 0) {
            owner = selectedOwner;
        }

        fprintf(tempFile, "%s,%s,%s,%s,%s,%s,%.2f,%d,%d",
                owner.name, owner.email, owner.vehicle_number, owner.vehicle_type,
                owner.start_location, owner.end_location, owner.price_per_km,
                owner.num_km, owner.num_prev_rides);

        for (int i = 0; i < owner.num_prev_rides; i++) {
            fprintf(tempFile, ",%s,%s,%s",
                    owner.prev_rides[i][0], owner.prev_rides[i][1], owner.prev_rides[i][2]);
        }
        fprintf(tempFile, "\n");
    }

    fclose(file);
    fclose(tempFile);

    remove(OWNER_CSV);
    rename("temp_owner.csv", OWNER_CSV);

    // Rewrite the updated commuter data to the CSV
    file = fopen(COMMUTER_CSV, "r+");
    if (!file) {
        perror("Unable to open commuter file");
        return;
    }

    tempFile = fopen("temp_commuter.csv", "w");
    if (!tempFile) {
        perror("Unable to open temporary file");
        fclose(file);
        return;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        Commuter commuter;
        char *token = strtok(buffer, ",");
        strcpy(commuter.name, token);
        commuter.num_prev_rides = atoi(strtok(NULL, ","));

        for (int i = 0; i < commuter.num_prev_rides; i++) {
            strcpy(commuter.prev_rides[i][0], strtok(NULL, ","));
            strcpy(commuter.prev_rides[i][1], strtok(NULL, ","));
            strcpy(commuter.prev_rides[i][2], strtok(NULL, ","));
        }

        if (strcmp(commuter.name, commuterName) == 0) {
            commuter = commuter;
        }

        fprintf(tempFile, "%s,%d", commuter.name, commuter.num_prev_rides);

        for (int i = 0; i < commuter.num_prev_rides; i++) {
            fprintf(tempFile, ",%s,%s,%s",
                    commuter.prev_rides[i][0], commuter.prev_rides[i][1], commuter.prev_rides[i][2]);
        }
        fprintf(tempFile, "\n");
    }

    fclose(file);
    fclose(tempFile);

    remove(COMMUTER_CSV);
    rename("temp_commuter.csv", COMMUTER_CSV);

    printf("Ride chosen successfully.\n");
}
