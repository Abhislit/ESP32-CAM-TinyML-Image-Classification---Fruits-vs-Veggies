# Edge Impulse: Training & Export

1. Create or sign in to **Edge Impulse** and make a new project.
2. **Upload data** for 3 classes (e.g., `apple`, `banana`, `potato`). You can start with the Kaggle fruit/veg dataset.
3. **Impulse Design**: Resize to **96x96**, set **grayscale** to reduce RAM.
4. **Learning Block**: **Transfer Learning** → **MobileNet V1 (96x96)** with a small **alpha** (e.g., 0.10).
5. **Data Augmentation**: enable flips, random crops, brightness jitter (Edge Impulse does this automatically).
6. **Train** and check accuracy / confusion matrix.
7. **Deployment**: *Arduino Library* → Download `.zip`.
8. **Unzip** into this repo at `libs/` (so headers like `<your_project_inferencing.h>` are available).

> In `arduino/basic_image_classification/basic_image_classification.ino` set:
> 
> ```c++
> #include <your_project_inferencing.h> // replace with the exact header from your EI library
> ```
> 
> Then compile & upload.
