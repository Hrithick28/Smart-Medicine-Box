import os
import numpy as np

base_dir = os.path.dirname(os.path.abspath(__file__))
model_path = os.path.abspath(os.path.join(base_dir, "..", "models", "face_model.tflite"))
header_path = os.path.join(base_dir, "face_model.h")

with open(model_path, "rb") as f:
    model_data = f.read()

# convert to C array format
hex_array = ", ".join(f"0x{b:02x}" for b in model_data)

c_code = f"""
#ifndef FACE_MODEL_H
#define FACE_MODEL_H

const unsigned int face_model_tflite_len = {len(model_data)};

const unsigned char face_model_tflite[] = {{
{hex_array}
}};

#endif
"""

with open(header_path, "w") as f:
    f.write(c_code)

print("face_model.h created successfully!")
print("Size:", len(model_data)/1024, "KB")