import cv2
import os

dataset_path = "dataset"

for root, dirs, files in os.walk(dataset_path):

    for file in files:

        if file.endswith(".jpg") or file.endswith(".png"):

            path = os.path.join(root, file)

            print("Processing:", path)

            img = cv2.imread(path)

            if img is None:
                print("Skipping:", path)
                continue

            img = cv2.resize(img, (320,240))
            img = cv2.GaussianBlur(img,(3,3),0)

            encode_param = [int(cv2.IMWRITE_JPEG_QUALITY), 30]
            result, encimg = cv2.imencode('.jpg', img, encode_param)
            img = cv2.imdecode(encimg,1)

            cv2.imwrite(path, img)

print("Dataset converted")