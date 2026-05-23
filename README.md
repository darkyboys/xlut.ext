# XLUT.ext - Xtended Look Up Table Extractor
XLUT.ext is an open source program which falls under Public Domain and it is used to generate an approximated 3D LUT (.cube only) from an original and graded image. 

## Where To Use ?
 - If you are a LUT Developer then you can edit an image first and then send both the original image and the edited images to the XLUT.ext in order to get the `.cube` lut that you can share with anyone if you wish.
 - If you are using custom LUTs and you accidently lost them in OS Reinstall or you deleted the LUTs accidently then you can always use your Original and Graded image samples to approximate that LUT.

 > Note: You need both the original and the graded version of the image. And when then the Generation isn't 1 to 1. It's an approximation based on the RGB Values.

## How To Install ?
before you install make sure that you have these tools and a Linux system (Prefered)
 - Open CV 4
 - GNU G++ or LLVM Clang++
 - Pkg Config
 - Git (Only to clone the repo)
 
Usually all these are installed already on most of the linux systems but please double check so that you can avoid any compilation issues later on.

Once the dependencies are satisfied just run these commands:
```bash
git clone https://github.com/darkyboys/xlut.ext
cd xlut.ext
g++ main.cpp -o xlut.ext \
    `pkg-config --cflags opencv4` \
    -lopencv_core \
    -lopencv_imgcodecs
echo "Done"
echo ""
```

These will make a `xlut.ext` directory inside which there will be a binary named `xlut.ext`, You can use this binary to generate the LUTs.

If you want to install this binary and clean (On Linux systems) then run these commands:

```bash
sudo mv xlut.ext/xlut.ext /usr/local/bin
rm -rf xlut.ext
```

This will ask for the sudo password (Only for move operation nothing shady).

## How To Use ?
Once installed the usage is very simple.

Follow this format.
```bash
xlut.ext original-image.jpg graded-image.jpg output.cube
```

So if your original image is o.jpg, graded image is g.jpg and you want to get o.cube as an output. You can do:

```bash
xlut.ext o.jpg g.jpg o.cube 
```

Feel free to change these values.

Thanks for reading.
Made by ghgltggamer/darkyboys in 2026 for LUT Production and Recovery at 12:54 5/23/26, Totally under the Public Domain.
