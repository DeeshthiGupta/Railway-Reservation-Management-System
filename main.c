#include <stdio.h>
#include <string.h>

#define MAX_TRAINS 10
#define MAX_BOOKINGS 500

typedef struct {
    int number;
    char name[40];
    char source[30];
    char destination[30];
    char departure[6];
    int departureMinutes;
    double fare;
    int totalSeats;
    int availableSeats;
} Train;

typedef struct {
    int pnr;
    int trainNumber;
    char passengerName[40];
    int seatNumber;
    int status; /* 1 = Confirmed, 2 = Waiting, 0 = Cancelled */
} Booking;

Train trains[MAX_TRAINS];
Booking bookings[MAX_BOOKINGS];

int trainCount = 5;
int bookingCount = 0;
int nextPNR = 1001;

/* ---------- INITIAL TRAIN DATA ---------- */

void initializeTrains(void) {
    trains[0] = (Train){12001, "Shatabdi_Express", "Delhi", "Jaipur",
                        "06:00", 360, 550.0, 3, 3};
    trains[1] = (Train){12915, "Ashram_Express", "Delhi", "Ahmedabad",
                        "15:20", 920, 720.0, 3, 3};
    trains[2] = (Train){12414, "Pooja_Express", "Jammu", "Ajmer",
                        "18:45", 1125, 850.0, 3, 3};
    trains[3] = (Train){12978, "Maru_Sagar", "Ajmer", "Ernakulam",
                        "09:30", 570, 1100.0, 3, 3};
    trains[4] = (Train){14659, "Runicha_Express", "Jaisalmer", "Delhi",
                        "17:10", 1030, 650.0, 3, 3};
}

/* ---------- TRAIN DETAILS MODULE ---------- */

int findTrainIndex(int trainNumber) {
    int i;

    for (i = 0; i < trainCount; i++) {
        if (trains[i].number == trainNumber) {
            return i;
        }
    }
    return -1;
}

void displayTrain(Train train) {
    printf("\nTrain Number   : %d", train.number);
    printf("\nTrain Name     : %s", train.name);
    printf("\nRoute          : %s to %s", train.source, train.destination);
    printf("\nDeparture      : %s", train.departure);
    printf("\nFare           : Rs. %.2f", train.fare);
    printf("\nAvailable Seats: %d/%d\n",
           train.availableSeats, train.totalSeats);
}

void showAllTrains(void) {
    int i;

    printf("\n========== AVAILABLE TRAINS ==========\n");

    for (i = 0; i < trainCount; i++) {
        displayTrain(trains[i]);
        printf("--------------------------------------\n");
    }
}

/* ---------- SEAT MANAGEMENT ---------- */

int findFreeSeat(int trainNumber) {
    int trainIndex = findTrainIndex(trainNumber);
    int seat, i;

    if (trainIndex == -1) {
        return -1;
    }

    for (seat = 1; seat <= trains[trainIndex].totalSeats; seat++) {
        int occupied = 0;

        for (i = 0; i < bookingCount; i++) {
            if (bookings[i].trainNumber == trainNumber &&
                bookings[i].status == 1 &&
                bookings[i].seatNumber == seat) {
                occupied = 1;
                break;
            }
        }

        if (!occupied) {
            return seat;
        }
    }

    return -1;
}

/* ---------- TICKET BOOKING MODULE ---------- */

void bookTicket(void) {
    int trainNumber, index, seat;
    char passengerName[40];

    if (bookingCount >= MAX_BOOKINGS) {
        printf("\nBooking storage is full.\n");
        return;
    }

    showAllTrains();

    printf("\nEnter train number: ");
    scanf("%d", &trainNumber);

    index = findTrainIndex(trainNumber);

    if (index == -1) {
        printf("Train not found.\n");
        return;
    }

    printf("Enter passenger name (one word): ");
    scanf("%39s", passengerName);

    bookings[bookingCount].pnr = nextPNR++;
    bookings[bookingCount].trainNumber = trainNumber;
    strcpy(bookings[bookingCount].passengerName, passengerName);

    seat = findFreeSeat(trainNumber);

    if (seat != -1) {
        bookings[bookingCount].seatNumber = seat;
        bookings[bookingCount].status = 1;
        trains[index].availableSeats--;

        printf("\nTicket booked successfully!\n");
        printf("PNR Number: %d\n", bookings[bookingCount].pnr);
        printf("Seat Number: %d\n", seat);
    } else {
        bookings[bookingCount].seatNumber = 0;
        bookings[bookingCount].status = 2;

        printf("\nNo seats available. Passenger added to waiting list.\n");
        printf("Waiting PNR: %d\n", bookings[bookingCount].pnr);
    }

    bookingCount++;
}

/* ---------- SEARCH MODULE ---------- */

void searchTrainByNumber(void) {
    int number, index;

    printf("\nEnter train number: ");
    scanf("%d", &number);

    index = findTrainIndex(number);

    if (index == -1) {
        printf("Train not found.\n");
    } else {
        printf("\nTrain found:\n");
        displayTrain(trains[index]);
    }
}

void searchTrainByRoute(void) {
    char source[30], destination[30];
    int i, found = 0;

    printf("\nEnter source (one word): ");
    scanf("%29s", source);

    printf("Enter destination (one word): ");
    scanf("%29s", destination);

    for (i = 0; i < trainCount; i++) {
        if (strcmp(trains[i].source, source) == 0 &&
            strcmp(trains[i].destination, destination) == 0) {
            displayTrain(trains[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No train found on this route.\n");
    }
}

void searchPassengerByPNR(void) {
    int pnr, i;

    printf("\nEnter PNR number: ");
    scanf("%d", &pnr);

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].pnr == pnr) {
            printf("\n========== BOOKING DETAILS ==========\n");
            printf("PNR          : %d\n", bookings[i].pnr);
            printf("Passenger    : %s\n", bookings[i].passengerName);
            printf("Train Number : %d\n", bookings[i].trainNumber);

            if (bookings[i].status == 1) {
                printf("Status       : Confirmed\n");
                printf("Seat Number  : %d\n", bookings[i].seatNumber);
            } else if (bookings[i].status == 2) {
                printf("Status       : Waiting List\n");
            } else {
                printf("Status       : Cancelled\n");
            }
            return;
        }
    }

    printf("PNR not found.\n");
}

/* ---------- WAITING LIST MODULE ---------- */

void promoteWaitingPassenger(int trainNumber) {
    int i, trainIndex, seat;

    trainIndex = findTrainIndex(trainNumber);
    if (trainIndex == -1) {
        return;
    }

    /* First waiting booking is promoted first (FIFO order). */
    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].trainNumber == trainNumber &&
            bookings[i].status == 2) {

            seat = findFreeSeat(trainNumber);

            if (seat != -1) {
                bookings[i].status = 1;
                bookings[i].seatNumber = seat;
                trains[trainIndex].availableSeats--;

                printf("\nWaiting passenger promoted!\n");
                printf("PNR: %d\n", bookings[i].pnr);
                printf("New Seat Number: %d\n", seat);
            }
            return;
        }
    }
}

/* ---------- CANCELLATION MODULE ---------- */

void cancelTicket(void) {
    int pnr, i, trainNumber, trainIndex;

    printf("\nEnter PNR to cancel: ");
    scanf("%d", &pnr);

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].pnr == pnr) {
            if (bookings[i].status == 0) {
                printf("This ticket is already cancelled.\n");
                return;
            }

            trainNumber = bookings[i].trainNumber;

            if (bookings[i].status == 1) {
                trainIndex = findTrainIndex(trainNumber);

                if (trainIndex != -1) {
                    trains[trainIndex].availableSeats++;
                }
            }

            bookings[i].status = 0;
            bookings[i].seatNumber = 0;

            printf("Ticket cancelled successfully.\n");

            if (bookings[i].status == 0) {
                promoteWaitingPassenger(trainNumber);
            }
            return;
        }
    }

    printf("Invalid PNR number.\n");
}

/* ---------- SORTING MODULE ---------- */

void sortTrains(void) {
    int choice, i, j;
    Train temp;

    printf("\nSort trains by:\n");
    printf("1. Train Number\n");
    printf("2. Departure Time\n");
    printf("3. Fare (Low to High)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3) {
        printf("Invalid sorting choice.\n");
        return;
    }

    /* Bubble Sort */
    for (i = 0; i < trainCount - 1; i++) {
        for (j = 0; j < trainCount - i - 1; j++) {
            int shouldSwap = 0;

            if (choice == 1 && trains[j].number > trains[j + 1].number) {
                shouldSwap = 1;
            } else if (choice == 2 &&
                       trains[j].departureMinutes >
                       trains[j + 1].departureMinutes) {
                shouldSwap = 1;
            } else if (choice == 3 &&
                       trains[j].fare > trains[j + 1].fare) {
                shouldSwap = 1;
            }

            if (shouldSwap) {
                temp = trains[j];
                trains[j] = trains[j + 1];
                trains[j + 1] = temp;
            }
        }
    }

    printf("\nTrains sorted successfully!\n");
    showAllTrains();
}

/* ---------- BOOKING REPORT MODULE ---------- */

void bookingReport(void) {
    int i;

    printf("\n========== BOOKING REPORT ==========\n");

    if (bookingCount == 0) {
        printf("No booking records found.\n");
        return;
    }

    for (i = 0; i < bookingCount; i++) {
        printf("\nPNR          : %d", bookings[i].pnr);
        printf("\nPassenger    : %s", bookings[i].passengerName);
        printf("\nTrain Number : %d", bookings[i].trainNumber);

        if (bookings[i].status == 1) {
            printf("\nStatus       : Confirmed");
            printf("\nSeat Number  : %d", bookings[i].seatNumber);
        } else if (bookings[i].status == 2) {
            printf("\nStatus       : Waiting List");
        } else {
            printf("\nStatus       : Cancelled");
        }

        printf("\n------------------------------------\n");
    }
}

/* ---------- MAIN FUNCTION ---------- */

int main(void) {
    int choice;

    initializeTrains();

    do {
        printf("\n\n");
        printf("========================================\n");
        printf("   RAILWAY RESERVATION MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf("1. Display All Trains\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. Search Train By Number\n");
        printf("5. Search Train By Route\n");
        printf("6. Search Passenger By PNR\n");
        printf("7. Sort Trains\n");
        printf("8. View Booking Report\n");
        printf("0. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                showAllTrains();
                break;
            case 2:
                bookTicket();
                break;
            case 3:
                cancelTicket();
                break;
            case 4:
                searchTrainByNumber();
                break;
            case 5:
                searchTrainByRoute();
                break;
            case 6:
                searchPassengerByPNR();
                break;
            case 7:
                sortTrains();
                break;
            case 8:
                bookingReport();
                break;
            case 0:
                printf("\nThank you for using Railway Reservation System!\n");
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
