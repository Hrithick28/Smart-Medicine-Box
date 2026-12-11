import cv2
import os

# CHANGE THIS TO YOUR ESP32 IP
ESP32_STREAM = "http://192.168.43.28:81/stream"

save_path = "esppics"

if not os.path.exists(save_path):
    os.makedirs(save_path)

cap = cv2.VideoCapture(ESP32_STREAM)

count = 0

print("Press SPACE to capture image")
print("Press Q to quit")

while True:

    ret, frame = cap.read()

    if not ret:
        print("Failed to get frame")
        break

    cv2.imshow("ESP32 Camera", frame)

    key = cv2.waitKey(1)

    # SPACE = capture
    if key == 32:
        img_name = f"{save_path}/img_{count}.jpg"
        cv2.imwrite(img_name, frame)
        print("Saved:", img_name)
        count += 1

    # Q = quit
    if key == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()