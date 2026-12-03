// % inkscape spiralNaru_continuous.svg --export-type=png --export-background-opacity=0 --export-filename=spiralNaru_continuous.png
// pdftoppm -png spiralNaru_continuous.pdf spiralNaru_continuous
// magick -density 300 spiralNaru_continuous.pdf -transparent white spiralNaru_continuous.png
#include <iostream>
#include <complex>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;
int main(){
    double width=3586.0;
    double height=3589.0;

    double opacity = 1; 
    complex<double> a(0.5*sqrt(3)/2, 0.5/2.0);
    complex<double> newa; 

    ofstream file("spiralNaru_continuous.svg");
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
         << "viewBox=\"-400 -1500 1200 1600 \">\n";
    file << "<g transform=\"scale(1,-1)\">\n";
    for (int k = 100; k > -100; k--)
    {
        double t = static_cast<double>(k)/10;
        newa = polar(pow(abs(a),t), t*arg(a));
        double newx = newa.real();
        double newy = newa.imag();
        double imageHeight = abs(newa);

        double imageWidth = imageHeight * width / height;
        double angle = - arg(newa)* 180.0 / M_PI;
        file << "<image href=\"naru.png\" "
        << "x=\"" <<  newx - imageWidth / 2 << "\" "
        << "y=\"" << newy - imageHeight / 2 << "\" "
        << "width=\"" << imageWidth << "\" "
        << "height=\"" << imageHeight << "\" "
        << "opacity=\"" << opacity << "\" "
        << "transform=\"rotate(" << 90-angle  << " " << newx << " " << newy << ")\"/>\n";
    }
    file << "</g>\n";
    file << "</svg>\n";
    file.close();
}