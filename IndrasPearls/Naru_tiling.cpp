// inkscape Naru_tiling.svg --export-type=png --export-width=2048 --export-background-opacity=0 --export-filename=Naru_tiling.png

#include <iostream>

#include <complex>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;
int main(){
    int width=3586.0;
    int height=3589.0;

    double opacity = 1; 
    complex<double> z(0.5*sqrt(3)/2, 0.5/2.0);

    complex<double> t2z = conj(z);
    complex<double> t3z = -1.0 * z;
    complex<double> t4z = -1.0 * t2z;
    complex<double> t5z = 1.0/z;
    complex<double> t6z = conj(t5z);
    complex<double> t7z = -1.0 * t5z;
    complex<double> t8z = -1.0 * t6z;

    complex<double> transformations[] = {
        z, t2z, t3z, t4z, t5z, t6z, t7z, t8z
    };
    ofstream file("Naru_tiling.svg");
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
         << "viewBox=\"-3 -3 6 6 \">\n";
    file << "<g transform=\"scale(1,-1)\">\n";

    for (const auto& tz : transformations){

        double newx = tz.real();
        double newy = tz.imag();
        double imageHeight = abs(tz);

        double imageWidth = imageHeight * width / height;
        double angle =  arg(tz)* 180.0 / M_PI;
        cout << angle << "\n";
        // cout << (newx - imageWidth / 2)  << "\n" << (newx + imageWidth / 2) << "\n";
        // cout << -(newy - imageHeight / 2)<< "\n" << -(newy + imageHeight / 2) << "\n";
    //     // double angle = arg(z);
        file << "<image href=\"naru.png\" "
        << "x=\"" <<  newx - imageWidth / 2 << "\" "
        << "y=\"" << newy - imageHeight / 2 << "\" "
        << "width=\"" << imageWidth << "\" "
        << "height=\"" << imageHeight << "\" "
        << "opacity=\"" << opacity << "\" "
        << "transform=\"rotate(" << 90+angle << " " << newx << " " << newy << ")\"/>\n";
    }
    
    file << "</g>\n";
    file << "</svg>\n";
    file.close();
}