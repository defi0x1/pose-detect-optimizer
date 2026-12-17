# ncnn-deep-head-pose
Simple implementation of deep head pose inference with ncnn with high performance and optimized resource. This project based on [deep-head-pose](https://github.com/natanielruiz/deep-head-pose) project by **Nataniel Ruiz**. Paper detail in [CVPR Workshop](https://arxiv.org/abs/1710.00925). I use [Retinaface](https://github.com/deepinsight/insightface/tree/master/detection/retinaface) for face detection step.

# Workflow
## Re-build ncnn for arbitrary platform.
  - Official ncnn document shown in detail [how to use and build ncnn](https://github.com/Tencent/ncnn#howto) for arbitrary platform.
  - If you use my docker environment, ncnn is already built inside at `/home/ncnn_original/build`. It contains ncnn shared/static library and tools to convert and quantize ncnn models.
## Convert models ncnn format.
  - As original deep head pose project used Pytorch framework. So, we need convert Pytorch model to ncnn model.
  - In ncnn wiki had detailed this guide [here](https://github.com/Tencent/ncnn/wiki/use-ncnn-with-pytorch-or-onnx). After convert pytorch to onnx format, you have to use ncnn build [tools](https://github.com/Tencent/ncnn/tree/master/tools/onnx) to convert onnx->ncnn. Inside my docker env, ready to use in `/home/ncnn_original/build/tools/onnx`
  - Notice, [Netron](https://netron.app/) support to visualize network in intuitive easy to get `input node` and `output node` as [specification of ncnn](https://github.com/Tencent/ncnn/wiki/param-and-model-file-structure)
## Build run test
### Run environment
  - `git clone https://github.com/defi0x1/pose-detect-optimizer`
  - `cd pose-detect-optimizer`
  - start env: `docker-compose up -d`
  - execute env: `docker exec -it deep-head-pose bash`
  - cd to source mounted: `cd /source`
  - cd to ncnn build library: `cd /home/ncnn_original`
### Cmake project
  - In project root inside docker: `mkdir -p build && cd build`
  - Cmake and build: `cmake ..` && `make`
  - Run test: `./main ../models ../images/cr7.jpg` (optional 3rd arg: output path, default `../images/output.jpg`)
 
  - Examples:
   
     ![cr7](images/cr7_headpose.jpg)
     
      
     ![m10](images/m10_headpose.jpg)
     
## Note during develop project
  - [create extractor instant](https://github.com/Tencent/ncnn/wiki/FAQ-ncnn-produce-wrong-result#create-new-extractor-for-each-image)
  - [normalize image](https://github.com/Tencent/ncnn/wiki/FAQ-ncnn-produce-wrong-result#pre-process)
  - [resize image](https://github.com/Tencent/ncnn/wiki/FAQ-ncnn-produce-wrong-result#pre-process)
  - This project in progress. So, it has many coding performance issues during develop process.
  - Quantized model version will be update ASAP.
## References
  - [deep-head-pose](https://github.com/natanielruiz/deep-head-pose)
  - [retinaface](https://github.com/deepinsight/insightface/tree/master/detection/retinaface)
  - [ncnn](https://github.com/Tencent/ncnn)
