// inkscape spiralNaru_continuous.svg --export-type=png --export-width=2048 --export-background-opacity=0 --export-filename=spiralNaru_continuous.png

#include <iostream>

#include <complex>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;
int main(){
    int width=3586;
    int height=3589;

    double opacity = 1; 
    complex<double> a(0.5*sqrt(3)/2, 0.5/2.0);
    complex<double> newa; 
    double min_x = 0;
    double max_x = 0;
    double min_y = 0;
    double max_y = 0;

    ofstream file("spiralNaru_continuous.svg");
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
         << "viewBox=\"-330 -1500 1190 1600 \">\n";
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
        min_x = min((newx - imageWidth / 2), min_x);
        max_x = max(max_x,(newx + imageWidth / 2));     
        min_y = min(-(newy - imageHeight / 2),min_y);
        max_y = max(-(newy + imageHeight / 2),max_y);
        file << "<image href=\"naru.png\" "
        << "x=\"" <<  newx - imageWidth / 2 << "\" "
        << "y=\"" << newy - imageHeight / 2 << "\" "
        << "width=\"" << imageWidth << "\" "
        << "height=\"" << imageHeight << "\" "
        << "opacity=\"" << opacity << "\" "
        << "transform=\"rotate(" << angle << " " << newx << " " << newy << ")\"/>\n";
    }    
    cout << min_x << "\t" << min_y << "\t" << max_x - min_x << "\t" << max_y - min_y << "\n";
    file << "</g>\n";
    file << "</svg>\n";
    file.close();
}