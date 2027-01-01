#Bus Station Payment System

stations = {
    1: "Kalanki",
    2: "New Bus Park",
    3: "Chabhil",
    4: "Gausala",
    5: "Koteshwor",
    6: "Gwarko"
}

per_station_cost = 15

print("====== BUS STATION PAYMENT SYSTEM ======")

for number, name in stations.items():
    print(number, ".", name)

pickup = int(input("Enter Pickup Point: "))
dropPoint = int(input("Enter Drop Point: "))

# Station validation
if pickup not in stations or dropPoint not in stations:
    print("Invalid station selection!")

elif pickup == dropPoint:
    print("Pickup and drop points cannot be the same!")

else:
    passengers = int(input("Enter number of passengers: "))

    print("\n1. One Way")
    print("2. Return Ticket")

    ticket = int(input("Select Ticket Type: "))

    travelled = abs(dropPoint - pickup)
    fare = travelled * per_station_cost

    if ticket == 2:
        fare = fare * 2

    elif ticket != 1:
        print("Invalid ticket type!")
        exit()

    print("\n1. Student")
    print("2. Normal")

    passenger_type = int(input("Passenger Type: "))

    if passenger_type == 1:
        fare = fare * 0.90

    elif passenger_type != 2:
        print("Invalid passenger type!")
        exit()

    totalcost = fare * passengers

    print("\n1. Cash")
    print("2. eSewa")
    print("3. Khalti")

    payment = int(input("Select Payment Method: "))

    if payment == 1:
        method = "Cash"
    elif payment == 2:
        method = "eSewa"
    elif payment == 3:
        method = "Khalti"
    else:
        print("Invalid payment method!")
        exit()

    print("\n========== PAYMENT RECEIPT ==========")
    print("Pickup Point:", stations[pickup])
    print("Drop Point:", stations[dropPoint])
    print("Passengers:", passengers)
    print("Ticket Type:", "Return" if ticket == 2 else "One Way")
    print("Passenger Category:",
          "Student" if passenger_type == 1 else "Normal")
    print("Payment Method:", method)
    print("-------------------------------------")
    print("Total Amount: Rs.", totalcost)
    print("=====================================")
