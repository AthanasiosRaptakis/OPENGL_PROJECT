Software is designed to run with two GPUs. One an integrated Intel GPU which renders the OpenGL window,
and a discrete NVIdia 5090 which takes care of the AI compute.

C++ project demonstrating the use of:
libcamera
TensorRT for YOLOv8 deployment
cuda-CV
OpenGL 
Multi-threading concepts like thread pinning, mutual exclusion, atomic, conditional variables

TO-DO:
1) Improve-Implement interfaces & cleanUp of Architectural Design of each Module
2)Activate YOLO in batches to fix small field of View
3)Expand Config so that the classifier Network and graphics assets are not using hardcoded paths
4) Implement DMA for OpenGL rendering and nvCV - YOLO activation ( Everything should be computed in GPU )
