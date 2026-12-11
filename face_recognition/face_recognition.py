import serial
import time

arduino = serial.Serial('COM11',9600)
time.sleep(2)
import os
import numpy as np
from PIL import Image

# image size for model
IMG_SIZE = 64

# get the current script directory
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
AUTHORIZED_LABEL = 0
CONF_THRESHOLD   = 0.92

# dataset paths
train_path = os.path.join(BASE_DIR, "dataset", "train")
test_path = os.path.join(BASE_DIR, "dataset", "test")


def load_dataset(path):

    images = []
    labels = []

    # fixed person order (DO NOT CHANGE)
    persons = sorted(os.listdir(path))
    print("Persons detected:", persons)
    print("Person -> Label Mapping:", persons)
    for person in persons:

        if person == "person1":
            label = 0   # authorized
        else:
            label = 1   # unauthorized

        person_path = os.path.join(path, person)

        if not os.path.isdir(person_path):
            continue

        for img_name in os.listdir(person_path):

            img_path = os.path.join(person_path, img_name)

            try:
                img = Image.open(img_path)
                img = img.convert("L")
                img = img.resize((IMG_SIZE, IMG_SIZE))

                img_array = np.array(img) / 255.0

                images.append(img_array)
                labels.append(label)

            except:
                print("Skipping file:", img_path)

    images = np.array(images)
    labels = np.array(labels)

    return images, labels


# load datasets
X_train, y_train = load_dataset(train_path)
X_test, y_test = load_dataset(test_path)

print("Training images shape:", X_train.shape)
print("Training labels shape:", y_train.shape)

print("Testing images shape:", X_test.shape)
print("Testing labels shape:", y_test.shape)

# reshape images for CNN
X_train = X_train.reshape(-1, 64, 64, 1)

X_test = X_test.reshape(-1, 64, 64, 1)

# convert labels to integers
y_train = y_train.astype("int")
y_test = y_test.astype("int")

print("After reshaping:")
print("X_train:", X_train.shape)
print("X_test:", X_test.shape)


import tensorflow as tf
np.random.seed(42)
tf.random.set_seed(42)
from tensorflow.keras.models import Sequential
from tensorflow.keras.layers import Conv2D, MaxPooling2D, Flatten, Dense
import tensorflow_model_optimization as tfmot


# build CNN model
prune_low_magnitude = tfmot.sparsity.keras.prune_low_magnitude

pruning_params = {
    'pruning_schedule': tfmot.sparsity.keras.PolynomialDecay(
        initial_sparsity=0.30,
        final_sparsity=0.80,
        begin_step=0,
        end_step=1000
    )
}

model = Sequential()

model.add(
    prune_low_magnitude(
        Conv2D(8, (3,3), activation='relu', input_shape=(64,64,1)),
        **pruning_params
    )
)

model.add(MaxPooling2D((2,2)))

model.add(
    prune_low_magnitude(
        Conv2D(16,(3,3),activation='relu'),
        **pruning_params
    )
)

model.add(MaxPooling2D((2,2)))

model.add(Flatten())

model.add(
    prune_low_magnitude(
        Dense(16,activation='relu'),
        **pruning_params
    )
)

num_classes = 2

model.add(Dense(num_classes,activation='softmax'))

model.compile(
    optimizer='adam',
    loss='sparse_categorical_crossentropy',
    metrics=['accuracy']
)

model.summary()

callbacks = [
    tfmot.sparsity.keras.UpdatePruningStep(),
]

history = model.fit(
    X_train,
    y_train,
    epochs=40,
    batch_size=16,
    validation_data=(X_test, y_test),
    callbacks=callbacks
)

# evaluate
loss, accuracy = model.evaluate(X_test, y_test)

print("Test Accuracy:", accuracy)

model = tfmot.sparsity.keras.strip_pruning(model)

models_dir = os.path.join(BASE_DIR, "models")
os.makedirs(models_dir, exist_ok=True)
h5_path = os.path.join(models_dir, "face_model.h5")
model.save(h5_path)

print("Model saved as models/face_model.h5")

size = os.path.getsize(h5_path)/1024
print("Model Size:", size,"KB")


def representative_dataset():
    for i in range(min(100,len(X_train))):
        img = X_train[i].reshape(1,64,64,1).astype(np.float32)
        yield [img]


converter = tf.lite.TFLiteConverter.from_keras_model(model)

# strong compression
converter.optimizations = [tf.lite.Optimize.DEFAULT]

converter.representative_dataset = representative_dataset

converter.target_spec.supported_ops = [tf.lite.OpsSet.TFLITE_BUILTINS_INT8]

converter.inference_input_type = tf.int8
converter.inference_output_type = tf.int8

tflite_model = converter.convert()

# save tflite model
tflite_path = os.path.join(models_dir, "face_model.tflite")
with open(tflite_path, "wb") as f:
    f.write(tflite_model)

print("TFLite model created")

size = os.path.getsize(tflite_path)/1024
print("TFLite Model Size:", size, "KB")


# ==============================
# FACE RECOGNITION USING CAMERA
# ==============================

import pygame
import pygame.camera
import cv2
from collections import deque

AUTHORIZED_LABEL = 0
CONF_THRESHOLD = 0.85

prediction_buffer = deque(maxlen=10)

pygame.init()
pygame.camera.init()

cam = pygame.camera.Camera(pygame.camera.list_cameras()[0], (640,480))
cam.start()

screen = pygame.display.set_mode((640,480))
pygame.display.set_caption("Face Recognition System")

font = pygame.font.SysFont("Arial",40)

face_cascade = cv2.CascadeClassifier(
    cv2.data.haarcascades + 'haarcascade_frontalface_default.xml'
)

 

running = True

while running:

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    frame = cam.get_image()
    screen.fill((0,0,0))   # blank black screen

    frame_str = pygame.image.tostring(frame,"RGB")
    img = Image.frombytes("RGB",(640,480),frame_str)

    cv_img = np.array(img)

    gray = cv2.cvtColor(cv_img, cv2.COLOR_BGR2GRAY)

    faces = face_cascade.detectMultiScale(gray,1.2,5)

    if len(faces) == 0:
        prediction_buffer.clear()
        arduino.write(b'N')   # no person
    for (x,y,w,h) in faces:

        # show camera frame only when face detected
        screen.blit(frame,(0,0))

        pygame.draw.rect(screen,(255,255,0),(x,y,w,h),3)

        face = gray[y:y+h, x:x+w]
        face = cv2.resize(face,(64,64))

        arr = face / 255.0
        arr = arr.reshape(1,64,64,1)

        pred = model.predict(arr, verbose=0)

        # confidence that the face is person1
        person1_conf = float(pred[0][AUTHORIZED_LABEL])

        print("Person1 Confidence:", person1_conf)

        prediction_buffer.append(person1_conf)

        avg_conf = sum(prediction_buffer) / len(prediction_buffer)

        if avg_conf > CONF_THRESHOLD:

            text  = "AUTHORIZED"
            color = (0,255,0)

            arduino.write(b'A')   # send to Arduino

        else:

            text  = "UNAUTHORIZED"
            color = (255,0,0)

            arduino.write(b'U')   # send to Arduino
        txt = font.render(text, True, color)

        screen.blit(txt,(x,y-40))

    pygame.display.update()

cam.stop()
pygame.quit()