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

float price[50];int flightID[50];
void print_destinations(void) {
    for (int i = 0; i < 50; i++) {
        printf("%d. %s \n", i + 1, destinations[i]);
    }
}
int main(){
    srand(time(NULL));
    for(int i = 0; i < 50; i++) {
        flightID[i] = (rand() % 900) + 100;
        availableSeats[i] = rand() % 20 + 1;
        price[i] = (rand() % 500) + 150.00;
    }

    int choice1;
    int choice2;

    char password[50];
    char pass[] = "admin123";

    while(1) {
        printf("==================================================\n");
        printf("       WELCOME TO THE KTL INTERNATIONAL AIRPORT    \n");
        printf("==================================================\n");
        printf("Log in as ==>>\n");
        printf("1. ADMIN PANEL\n2. LOGIN TO BOOK FLIGHT\n3. EXIT\n:");
        scanf("%d", &choice1);

        if (choice1 == 1){
            printf("Enter password to login as admin: ");
            scanf("%s", password);

            if (strcmp(password, pass) == 0){
                printf("\nYou are successfully logged in as admin\n\n");
                printf("\n==================================================\n");
                printf("\n       WELCOME TO THE ADMIN PANEL    \n");
                printf("\n==================================================\n");

                while(1){
                    printf("\n--- Actions For Admin ---\n");
                    printf("1. Confirm Online Bookings / View Destinations\n");
                    printf("2. Logout / Back to Main Menu\n:");
                    scanf("%d", &choice2);

                    if (choice2 == 1) {
                        print_destinations();
                    } else if (choice2 == 2) {
                        break;
                    } else {
                        printf("Invalid choice! Try again.\n");
                    }
                }
            } else {
                printf("Incorrect password!\n");
            }

        }
        else if (choice1 == 2) {
            while(1) {
                printf("\n...--- Flight Booking Menu ---...\n");
                printf("1. View Destinations\n");
                printf("2. Book Flight\n");
                printf("3. Back to Main Menu\n:");
                scanf("%d", &choice2);

                if (choice2 == 1) {
                    print_destinations();
                }
                else if (choice2 == 2) {
                    int dest_choice, seats;
                    print_destinations();
                    printf("Enter destination number (1-50): ");
                    scanf("%d", &dest_choice);

                    if (dest_choice >= 1 && dest_choice <= 50) {

                        int idx = dest_choice - 1;
                        int choice3;
                        char cardNumber[20];
                        char cardPassword[20];
                        float enteredAmount;
                        float totalAmount;

                        printf("Selected: %s (Flight ID: %d, Available Seats: %d, Price: %.2f)\n",
                               destinations[idx], flightID[idx], availableSeats[idx], price[idx]);

                        printf("Enter number of seats to book: ");
                        scanf("%d", &seats);

                        totalAmount = seats * price[idx];

                        printf("Total amount to pay = %.2f\n", totalAmount);
                        printf("\n--- Flight Payment Menu ---\n");
                        printf("choose payment method:\n");

                        printf("1. M-pesa\n");
                        printf("2. Credit or Visa card\n");
                        printf("3. Paypal\n:");
                        scanf("%d", &choice3);

                        if(choice3 == 1) {
                            while(1) {
                                printf("\nEnter 10-digit phone number: ");
                                scanf("%s", cardNumber);
                                printf("Enter card password/PIN: ");
                                scanf("%s", cardPassword);
                                printf("Enter payment amount: $");
                                scanf("%f", &enteredAmount);

                                if (enteredAmount == totalAmount) {
                                    printf("\nProcessing card payment...\n");
                                    break;
                                } else {
                                    printf("\n[ERROR] Entered amount ($%.2f) does not match the required amount ($%.2f)!\n", enteredAmount, totalAmount);
                                    printf("Please retry your payment details.\n");

                                }
                            }
                        }else if(choice3 == 2) {
                            while(1) {
                                printf("\nEnter 11-digit card number: ");
                                scanf("%s", cardNumber);
                                printf("Enter card password/PIN: ");
                                scanf("%s", cardPassword);
                                printf("Enter payment amount: $");
                                scanf("%f", &enteredAmount);

                                if (enteredAmount == totalAmount) {
                                    printf("\nProcessing card payment...\n");
                                    break;
                                } else {
                                    printf("\n[ERROR] Entered amount ($%.2f) does not match the required amount ($%.2f)!\n", enteredAmount, totalAmount);
                                    printf("Please retry your payment details.\n");

                                }
                            }
                        }else {
                            while(1) {
                                printf("\nEnter mobile wallet password/PIN: ");
                                scanf("%s", cardPassword);
                                printf("Enter payment amount: $");
                                scanf("%f", &enteredAmount);

                                if (enteredAmount == totalAmount) {
                                    printf("\nProcessing mobile wallet checkout...\n");
                                    break;
                                break;
                                } else {
                                    printf("\n[ERROR] Entered amount ($%.2f) does not match the required amount ($%.2f)!\n", enteredAmount, totalAmount);
                                    printf("Please retry your payment details.\n");
                                }
                            }
                        }


                        if (seats > 0 && seats <= availableSeats[idx]) {
                            availableSeats[idx] = availableSeats[idx] - seats;
                            printf("==================================================\n");
                            printf("       YOUR BOOKING RECEIPT    \n");
                            printf("==================================================\n");
                            printf("Booking successful! Total cost: %.2f\n", seats * price[idx]);
                            printf(" Number of seats booked : %d\n", seats);
                            printf(" TOTAL PAID      : $%.2f\n", totalAmount);
                            printf(" Payment Status  : VERIFIED & COMPLETED\n");
                            printf("==================================================\n");
                            printf("Remaining seats: %d\n", availableSeats[idx]);
                        } else {
                            printf("Invalid seat amount or not enough seats available!\n");
                        }
                    } else {
                        printf("Invalid destination choice!\n");
                    }
                }
                else if (choice2 == 3) {

                    break;
                } else {
                    printf("Invalid choice! Try again.\n");
                }
            }
        }
        else if (choice1 == 3) {
            printf("Exiting system. Goodbye!\n");
            break;
        }
        else {
            printf("Invalid choice! Please choose 1, 2, or 3.\n");
        }
    }
    return 0;
}


