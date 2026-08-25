#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

char destinations[50][50] = {
    "New_York", "London", "Paris", "Tokyo", "Dubai",
    "Singapore", "Bangkok", "Seoul", "Sydney", "Cape_Town",
    "Cairo", "Nairobi", "Mumbai", "Beijing", "Rome",
    "Barcelona", "Amsterdam", "Berlin", "Vienna", "Madrid",
    "Toronto", "Los_Angeles", "Chicago", "Miami", "Mexico_City",
    "Sao_Paulo", "Buenos_Aires", "Lima", "Bogota", "Santiago",
    "Istanbul", "Athens", "Moscow", "Stockholm", "Oslo",
    "Copenhagen", "Helsinki", "Dublin", "Lisbon", "Prague",
    "Budapest", "Warsaw", "Zurich", "Geneva", "Brussels",
    "Auckland", "Manila", "Jakarta", "Kuala_Lumpur", "Hong_Kong"
};

int availableSeats[50];
float price[50];
int flightID[50];
int seatTaken[50][20] = {0};

void print_destinations(void);
void changePassword(char password[]);

int main() {
    srand(time(NULL));

    for (int i = 0; i < 50; i++) {
        flightID[i] = (rand() % 900) + 100;
        availableSeats[i] = 20;
        price[i] = (rand() % 500) + 150.00;
    }

    int choice1, choice2;
    char password[50] = "admin123";

    while (1) {
        printf("\n==================================================\n");
        printf("       WELCOME TO THE KTL INTERNATIONAL AIRPORT\n");
        printf("==================================================\n");
        printf("1. ADMIN PANEL\n");
        printf("2. LOGIN TO BOOK FLIGHT\n");
        printf("3. EXIT\n:");
        scanf("%d", &choice1);

        if (choice1 == 1) {
            char enteredPassword[50];

            printf("Enter password: ");
            scanf("%49s", enteredPassword);

            if (strcmp(enteredPassword, password) == 0) {
                printf("\nSuccessfully logged in as admin.\n");

                while (1) {
                    printf("\n--- ADMIN PANEL ---\n");
                    printf("1. View Destinations\n");
                    printf("2. View Seat Status\n");
                    printf("3. Change Password\n");
                    printf("4. Logout\n:");
                    scanf("%d", &choice2);

                    if (choice2 == 1) {
                        print_destinations();
                    }

                    else if (choice2 == 2) {
                        int d;
                        print_destinations();

                        printf("Enter destination number: ");
                        scanf("%d", &d);

                        if (d >= 1 && d <= 50) {
                            int idx = d - 1;

                            printf("\n%s - Seat Status\n", destinations[idx]);

                            for (int i = 0; i < 20; i++) {
                                if (seatTaken[idx][i])
                                    printf("Seat %d: TAKEN\n", i + 1);
                                else
                                    printf("Seat %d: AVAILABLE\n", i + 1);
                            }
                        }
                        else {
                            printf("Invalid destination!\n");
                        }
                    }

                    else if (choice2 == 3) {
                        changePassword(password);
                    }

                    else if (choice2 == 4) {
                        break;
                    }

                    else {
                        printf("Invalid choice!\n");
                    }
                }
            }
            else {
                printf("Incorrect password!\n");
            }
        }

        else if (choice1 == 2) {
            while (1) {
                printf("\n--- FLIGHT BOOKING ---\n");
                printf("1. View Destinations\n");
                printf("2. Book Flight\n");
                printf("3. Back\n:");
                scanf("%d", &choice2);

                if (choice2 == 1) {
                    print_destinations();
                }

                else if (choice2 == 2) {
                    int dest_choice, seats;
                    print_destinations();

                    printf("Enter destination number: ");
                    scanf("%d", &dest_choice);

                    if (dest_choice >= 1 && dest_choice <= 50) {
                        int idx = dest_choice - 1;

                        printf("\nSelected: %s\n", destinations[idx]);
                        printf("Flight ID: %d\n", flightID[idx]);
                        printf("Available seats: %d\n", availableSeats[idx]);
                        printf("Price: %.2f\n", price[idx]);

                        printf("Enter number of seats: ");
                        scanf("%d", &seats);

                        if (seats <= 0 || seats > availableSeats[idx]) {
                            printf("Invalid number of seats!\n");
                            continue;
                        }

                        printf("\nAvailable seat numbers: ");

                        for (int i = 0; i < 20; i++) {
                            if (!seatTaken[idx][i])
                                printf("%d ", i + 1);
                        }

                        printf("\n");

                        int selectedSeats[20];

                        for (int i = 0; i < seats; i++) {
                            while (1) {
                                int seat;
                                int duplicate = 0;

                                printf("Enter seat number for passenger %d: ",
                                       i + 1);
                                scanf("%d", &seat);

                                if (seat < 1 || seat > 20) {
                                    printf("Seat must be between 1 and 20.\n");
                                    continue;
                                }

                                if (seatTaken[idx][seat - 1]) {
                                    printf("Seat already taken!\n");
                                    continue;
                                }

                                for (int j = 0; j < i; j++) {
                                    if (selectedSeats[j] == seat)
                                        duplicate = 1;
                                }

                                if (duplicate) {
                                    printf("You already selected that seat!\n");
                                    continue;
                                }

                                selectedSeats[i] = seat;
                                break;
                            }
                        }

                        float totalAmount = seats * price[idx];
                        printf("Total amount: %.2f\n", totalAmount);

                        int payment;
                        float enteredAmount;
                        char paymentInfo[30];

                        printf("\n1. M-pesa\n");
                        printf("2. Credit/Visa Card\n");
                        printf("3. Paypal\n:");
                        scanf("%d", &payment);

                        printf("Enter payment number/account: ");
                        scanf("%29s", paymentInfo);

                        printf("Enter payment amount: $");
                        scanf("%f", &enteredAmount);

                        if (enteredAmount != totalAmount) {
                            printf("Incorrect payment amount!\n");
                            continue;
                        }

                        for (int i = 0; i < seats; i++)
                            seatTaken[idx][selectedSeats[i] - 1] = 1;

                        availableSeats[idx] -= seats;

                        printf("\n==================================================\n");
                        printf("             BOOKING RECEIPT\n");
                        printf("==================================================\n");
                        printf("Destination: %s\n", destinations[idx]);
                        printf("Flight ID: %d\n", flightID[idx]);
                        printf("Seats: ");

                        for (int i = 0; i < seats; i++)
                            printf("%d ", selectedSeats[i]);

                        printf("\nTotal Paid: $%.2f\n", totalAmount);
                        printf("Payment Status: COMPLETED\n");
                        printf("Remaining Seats: %d\n", availableSeats[idx]);
                        printf("==================================================\n");
                    }

                    else {
                        printf("Invalid destination!\n");
                    }
                }

                else if (choice2 == 3) {
                    break;
                }

                else {
                    printf("Invalid choice!\n");
                }
            }
        }

        else if (choice1 == 3) {
            printf("Exiting system. Goodbye!\n");
            break;
        }

        else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

void print_destinations(void) {
    for (int i = 0; i < 50; i++)
        printf("%d. %s\n", i + 1, destinations[i]);
}

void changePassword(char password[]) {
    char current[50], newPassword[50];

    printf("Enter current password: ");
    scanf("%49s", current);

    if (strcmp(current, password) != 0) {
        printf("Incorrect password!\n");
        return;
    }

    printf("Enter new password: ");
    scanf("%49s", newPassword);

    strcpy(password, newPassword);

    printf("Password changed successfully!\n");
}
