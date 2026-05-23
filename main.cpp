#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>

using namespace cv;
using namespace std;

struct LUTCell {
    Vec3f color = Vec3f(0,0,0);
    int count = 0;
};

int main(int argc, char** argv)
{
    if (argc < 4) {
        cout << "Usage: xlut.ext original.png graded.png output.cube\n";
        return -1;
    }

    string originalPath = argv[1];
    string gradedPath   = argv[2];
    string outputPath   = argv[3];

    Mat original = imread(originalPath);
    Mat graded   = imread(gradedPath);

    if (original.empty() || graded.empty()) {
        cout << "Error loading images\n";
        return -1;
    }

    if (original.size() != graded.size()) {
        cout << "Images must be same size\n";
        return -1;
    }

    const int LUT_SIZE = 33;
    const int TOTAL = LUT_SIZE * LUT_SIZE * LUT_SIZE;

    vector<LUTCell> lut(TOTAL);

    auto index3D = [&](int r, int g, int b) {
        return r + g * LUT_SIZE + b * LUT_SIZE * LUT_SIZE;
    };

    // Build LUT from pixel correspondences
    for (int y = 0; y < original.rows; y++) {
        for (int x = 0; x < original.cols; x++) {

            Vec3b inPix  = original.at<Vec3b>(y, x);
            Vec3b outPix = graded.at<Vec3b>(y, x);

            float r = inPix[2] / 255.0f;
            float g = inPix[1] / 255.0f;
            float b = inPix[0] / 255.0f;

            int ri = min(int(r * (LUT_SIZE - 1)), LUT_SIZE - 1);
            int gi = min(int(g * (LUT_SIZE - 1)), LUT_SIZE - 1);
            int bi = min(int(b * (LUT_SIZE - 1)), LUT_SIZE - 1);

            int idx = index3D(ri, gi, bi);

            lut[idx].color += Vec3f(
                outPix[2] / 255.0f,
                outPix[1] / 255.0f,
                outPix[0] / 255.0f
            );

            lut[idx].count++;
        }
    }

    // Normalize cells
    for (auto& cell : lut) {
        if (cell.count > 0) {
            cell.color /= float(cell.count);
        }
    }

    // Fill empty cells with identity
    for (int b = 0; b < LUT_SIZE; b++) {
        for (int g = 0; g < LUT_SIZE; g++) {
            for (int r = 0; r < LUT_SIZE; r++) {

                int idx = index3D(r,g,b);

                if (lut[idx].count == 0) {
                    lut[idx].color = Vec3f(
                        r / float(LUT_SIZE - 1),
                                           g / float(LUT_SIZE - 1),
                                           b / float(LUT_SIZE - 1)
                    );
                }
            }
        }
    }

    // Write .cube file
    ofstream file(outputPath);

    file << "TITLE \"Generated LUT\"\n";
    file << "LUT_3D_SIZE " << LUT_SIZE << "\n";
    file << "DOMAIN_MIN 0.0 0.0 0.0\n";
    file << "DOMAIN_MAX 1.0 1.0 1.0\n\n";

    for (int b = 0; b < LUT_SIZE; b++) {
        for (int g = 0; g < LUT_SIZE; g++) {
            for (int r = 0; r < LUT_SIZE; r++) {

                int idx = index3D(r,g,b);

                Vec3f c = lut[idx].color;

                file << c[0] << " "
                << c[1] << " "
                << c[2] << "\n";
            }
        }
    }

    file.close();

    cout << "LUT written to " << outputPath << endl;

    return 0;
}
