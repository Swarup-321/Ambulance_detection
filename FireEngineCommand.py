import requests

# Blynk credentials
BLYNK_AUTH_TOKEN = "sHhplNcnhrASiGR8vvr1ZluiZ7Wkh0hT"
BLYNK_URL = "http://blynk.cloud/external/api/update"

def send_message(message):
    virtual_pin = "V0"  # Datastream for V0 as String
    url = f"{BLYNK_URL}?token={BLYNK_AUTH_TOKEN}&{virtual_pin}={message}"
    response = requests.get(url)
    if response.status_code == 200:
        print(f"Message sent to Blynk: {message}")
    else:
        print(f"Failed to send message. Status code: {response.status_code}")

# def main():
#     while True:
#         print("\nChoose an option to send a message to Blynk:")
#         print("1. Ambulance on signal (blinking effect).")
#         print("2. Fire Engine on signal (blinking effect).")
#         print("3. Normal mode (default safety messages).")
#         print("3. Send custom message.")
#         print("4. Exit.")
        
#         choice = input("Enter your choice (1/2/3/4/5): ").strip()
        
#         if choice == "1":
#             send_message("ambulance")  # Trigger ambulance blinking effect
#         elif choice == "2":
#             send_message("FireEngine") 
#         elif choice == "3":
#             send_message("")  # Empty message triggers default messages
#         elif choice == "3":
#             custom_message = input("Enter your custom message: ").strip()
#             send_message(custom_message)
#         elif choice == "4":
#             print("Exiting...")
#             break
#         else:
#             print("Invalid choice. Please try again.")

# if __name__ == "__main__":
#     main()
