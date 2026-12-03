// inkscape Naru_tiling.svg --export-type=png --export-width=2048 --export-background-opacity=0 --export-filename=Naru_tiling.png

#include <iostream>

#include <complex>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;

complex<double> conjugate(complex<double> z)
{
    return conj(z);
}
complex<double> inversion(complex<double> z)
{
    return 1.0/conj(z);
}
complex<double> reflection(complex<double> z)
{
    return -1.0 * z;
}

int main(){
    int width=3586.0;
    int height=3589.0;

    double opacity = 1; 
    complex<double> z(0.5*sqrt(3)/2, 0.5/2.0);
    ofstream file("Naru_tiling.svg");
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
         << "viewBox=\"-3 -3 6 6 \">\n";
    file << "<g transform=\"scale(1,-1)\">\n";

    for (int k = 0; k <2 ; k++){
        for (int k = 0; k <2 ; k++){
            for (int k = 0; k <2 ; k++){
                double newx = z.real();
                double newy = z.imag();
                double imageHeight = abs(z);

                double imageWidth = imageHeight * width / height;
                double angle =  arg(z)* 180.0 / M_PI;
                cout << angle << "\n";        
                file << "<image href=\"naru.png\" "
                << "x=\"" <<  newx - imageWidth / 2 << "\" "
                << "y=\"" << newy - imageHeight / 2 << "\" "
                << "width=\"" << imageWidth << "\" "
                << "height=\"" << imageHeight << "\" "
                << "opacity=\"" << opacity << "\" "
                << "transform=\"rotate(" << 90+angle << " " << newx << " " << newy << ")\"/>\n";
                z = conjugate(z);
                }
            z = inversion(z);
            }
        z = reflection(z);
    }    
    file << "</g>\n";
    file << "</svg>\n";
    file.close();
}