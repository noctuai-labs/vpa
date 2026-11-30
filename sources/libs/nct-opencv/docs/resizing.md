# Preprocessing and result reproduction from Python

## Resize

There is a problem with resize (checked latest version 4.7.0).
Everything is fine until the execution is done on GPU device with `cuda::GPUMat`.

OpenCV supports multiple resize methods (pixel color calculation variants):

* `cv::INTERL_NEAREST`
* `cv::INTER_LINEAR` (bilinear interpolation)
* `cv::INTER_CUBIC` (bicubic interpolation)
* `cv::INTER_AREA` (the slowest option) 

The GPU API seems not to react correctly on provided parameters.
Things work fine only on CPU version.

Issues on GitHub:

[Old Opencv issue](https://github.com/opencv/opencv/issues/4728)


[Performance of different methods](https://www.simonwenkel.com/notes/software_libraries/opencv/resizing-images-using-nvidia-gpus-opencv-pytorch-tensorflow.html)

### Results

#### Reference frames

`cv2.INTER_LINEAR`

![](images/reference_bilinear.png)

`cv2.INTER_NEAREST`

![](images/reference_nearest.png)

`cv2.INTER_AREA`

![](images/reference_area.png)

Differences are not visible with naked eye.

#### VPA comparision

(Checked on GPU execution with OpenCV 4.7.0 version built)

All errors are given per channel in pixel value (RGB frames) - Pixels were represented by `uint8` values.

Python: **INTER_LINEAR**
VPA: **INTER_LINEAR**

![](images/linear-linear-470.png)

```
mean: 4.016723048744019, min: 0, max: 127
```

Python: **INTER_NEAREST**
VPA: **INTER_LINEAR**

![](images/nearest-linear-470.png)

```
mean: 2.1690558961323765, min: 0, max: 112
```

Python: **INTER_LINEAR**
VPA: **INTER_NEAREST**

![](images/linear-nearest-vpa-470.png)

```
mean: 5.574154891846092, min: 0, max: 169
```

Python: **INTER_NEAREST**
VPA: **INTER_NEAREST**

```
mean: 0.0, min: 0, max: 0
```

Python: **INTER_LINEAR**
VPA: **INTER_AREA**

![](images/linear-area-470.png)

```
mean: 1.3779655103668262, min: 0, max: 41
```

Python: **INTER_NEAREST**
VPA: **INTER_AREA**

![](images/nearest-area-470.png)
```
mean: 5.0844469572368425, min: 0, max: 148
```

Python: **INTER_AREA**
VPA: **INTER_AREA**

![](images/area-area-470.png)

```
mean: 0.0017553204744816587, min: 0, max: 1
```

Summary:

Python:
* INTER_LINEAR (most popular used)
* INTER_NEAREST (quickest, but worst result)
* INTER_AREA (the slowest method)

VPA CPP:

* INTER_LINEAR (does not work correctly)
* INTER_NEAREST (reproduces almost exact to nearest from python)
* INTER_AREA (good reproduction, and low error to INTER_LINEAR from Python)





