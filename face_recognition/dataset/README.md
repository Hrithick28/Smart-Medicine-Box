# Private Face Dataset Directory

> [!IMPORTANT]
> **Privacy Protection:** Personal face dataset images (`train/` and `test/` folders) are intentionally **excluded** from this public repository via `.gitignore` so no individual photos are exposed.

## Expected Local Structure

To train or evaluate `../face_recognition.py` locally, populate this folder with your own images:

```text
face_recognition/dataset/
├── train/
│   ├── person1/    # Authorized user images (label 0)
│   └── person2/    # Unauthorized / other user images (label 1)
└── test/
    ├── person1/    # Authorized validation images
    └── person2/    # Unauthorized validation images
```

*(Optional)* Run `python ../pixred.py` to resize images to `320×240` with Gaussian smoothing and JPEG compression before training.
