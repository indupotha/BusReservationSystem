#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ----------- Seat Node ----------- //
typedef struct Seat {
    int seat_number;
    int reserved;
    char name[50];
    int age;
    char gender[10];
    struct Seat* next;
} Seat;

// ----------- Bus Node ----------- //
typedef struct Bus {
    int bus_id;
    char name[50];
    char source[50];
    char destination[50];
    char departure_time[20];
    int fare;
    Seat* seats_head;
    struct Bus* next;
} Bus;

// ----------- Seat Functions ----------- //
Seat* createseat(int total) {
    Seat *head = NULL, *temp = NULL;
    for (int i = 1; i <= total; i++) {
        Seat* newSeat = (Seat*)malloc(sizeof(Seat));
        newSeat->seat_number = i;
        newSeat->reserved = 0;
        newSeat->next = NULL;
        if (!head) {
            head = temp = newSeat;
        } else {
            temp->next = newSeat;
            temp = newSeat;
        }
    }
    return head;
}

// ----------- Admin Functions ----------- //
Bus* add_bus(Bus* head, int id, char* name, char* src, char* dest, char* time, int fare) {
    Bus* newBus = (Bus*)malloc(sizeof(Bus));
    newBus->bus_id = id;
    strcpy(newBus->name, name);
    strcpy(newBus->source, src);
    strcpy(newBus->destination, dest);
    strcpy(newBus->departure_time, time);
    newBus->fare = fare;
    newBus->seats_head = createseat(30);
    newBus->next = NULL;

    if (!head) return newBus;

    Bus* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newBus;
    return head;
}

void view_all_buses(Bus* head) {
    if (!head) {
        printf("No buses available.\n");
        return;
    }
    Bus* temp = head;
    while (temp) {
        printf("\nBus ID: %d\nName: %s\nSource: %s\nDestination: %s\nTime: %s\nFare: %d\n",
            temp->bus_id, temp->name, temp->source, temp->destination, temp->departure_time, temp->fare);
        printf("-----------------------------\n");
        temp = temp->next;
    }
}

Bus* delete_bus_by_id(Bus* head) {
    if (!head) return NULL;

    int id;
    printf("Enter Bus ID to delete: ");
    scanf("%d", &id);

    Bus *temp = head, *prev = NULL;

    if (temp && temp->bus_id == id) {
        head = temp->next;
        free(temp);
        printf("Bus deleted successfully.\n");
        return head;
    }

    while (temp && temp->bus_id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        printf("Bus not found.\n");
        return head;
    }

    prev->next = temp->next;
    free(temp);
    printf("Bus deleted successfully.\n");
    return head;
}

Bus* admin_panel(Bus* head) {
    int ch;
    while (1) {
        printf("\n--- Admin Panel ---\n");
        printf("1. Add Bus\n2. View Buses\n3. Delete Bus\n4. Exit Admin Panel\nEnter choice: ");
        scanf("%d", &ch);
        if (ch == 1) {
            int id, fare;
            char name[50], src[50], dest[50], time[20];
            printf("Enter Bus ID: "); scanf("%d", &id);
            printf("Enter Bus Name: "); scanf("%s", name);
            printf("Enter Source: "); scanf("%s", src);
            printf("Enter Destination: "); scanf("%s", dest);
            printf("Enter Departure Time: "); scanf("%s", time);
            printf("Enter Fare: "); scanf("%d", &fare);
            head = add_bus(head, id, name, src, dest, time, fare);
        } else if (ch == 2) {
            view_all_buses(head);
        } else if (ch == 3) {
            head = delete_bus_by_id(head);
        } else if (ch == 4) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return head;
}

// ----------- User Functions ----------- //
Bus* find_bus_by_id(Bus* head, int id) {
    while (head) {
        if (head->bus_id == id) return head;
        head = head->next;
    }
    return NULL;
}

void view_available_seats(Seat* head) {
    while (head) {
        if (!head->reserved)
            printf("Seat %d is available\n", head->seat_number);
        head = head->next;
    }
}

void book_seat(Seat* head, int bus_id) {
    int num;
    char name[50], gender[10];
    int age;
    printf("Enter seat number to book: "); scanf("%d", &num);
    while (head) {
        if (head->seat_number == num && !head->reserved) {
            printf("Enter Name: "); scanf("%s", name);
            printf("Enter Age: "); scanf("%d", &age);
            printf("Enter Gender: "); scanf("%s", gender);
            head->reserved = 1;
            strcpy(head->name, name);
            head->age = age;
            strcpy(head->gender, gender);

            // Save booking to file
            FILE *fp = fopen("bookings.txt", "a");
            if (fp != NULL) {
                fprintf(fp, "%d %d %s %d %s\n", bus_id, head->seat_number, name, age, gender);
                fclose(fp);
            } else {
                printf("Error saving booking to file.\n");
            }

            printf("Booking confirmed!\n");
            return;
        }
        head = head->next;
    }
    printf("Seat not available or already booked.\n");
}

void user_panel(Bus* head) {
    int ch, bus_id;
    Bus* selected;
    while (1) {
        printf("\n--- User Panel ---\n");
        printf("1. View Buses\n2. View Seats\n3. Book Seat\n4. Exit\nEnter choice: ");
        scanf("%d", &ch);
        if (ch == 1) {
            view_all_buses(head);
        } else if (ch == 2 || ch == 3) {
            printf("Enter Bus ID: ");
            scanf("%d", &bus_id);
            selected = find_bus_by_id(head, bus_id);
            if (!selected) {
                printf("Bus not found.\n");
                continue;
            }
            if (ch == 2) view_available_seats(selected->seats_head);
            if (ch == 3) book_seat(selected->seats_head, selected->bus_id);
        } else if (ch == 4) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
}

// ----------- File Handling ----------- //
void load_bookings(Bus* bus_head) {
    FILE *fp = fopen("bookings.txt", "r");
    if (!fp) return;

    int bus_id, seat_number, age;
    char name[50], gender[10];

    while (fscanf(fp, "%d %d %s %d %s", &bus_id, &seat_number, name, &age, gender) == 5) {
        Bus* bus = find_bus_by_id(bus_head, bus_id);
        if (bus) {
            Seat* seat = bus->seats_head;
            while (seat) {
                if (seat->seat_number == seat_number) {
                    seat->reserved = 1;
                    strcpy(seat->name, name);
                    seat->age = age;
                    strcpy(seat->gender, gender);
                    break;
                }
                seat = seat->next;
            }
        }
    }

    fclose(fp);
}

// ----------- Main Function ----------- //
int main() {
    Bus* busHead = NULL;
    int userType;

    while (1) {
        printf("\n1. Admin\n2. User\n3. Exit\nChoose login type: ");
        scanf("%d", &userType);

        if (userType == 1) {
            busHead = admin_panel(busHead);
            load_bookings(busHead);  // Load bookings after any new buses are added
        } else if (userType == 2) {
            load_bookings(busHead);  // Ensure bookings are loaded before user interaction
            user_panel(busHead);
        } else if (userType == 3) {
            printf("Exiting program...\n");
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
} 
