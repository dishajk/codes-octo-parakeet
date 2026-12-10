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
    complex<double> point; 
    complex<double> z(0.5*sqrt(3)/2, 0.5/2.0);
    vector<pair<double, double>> naru_points;
    ifstream naruPointsFile("naru_points.csv");

if (!naruPointsFile.is_open()) {
    cerr << "Cannot open naru_points.csv" << endl;
    return 1;
}
    string line;
    while (getline(naruPointsFile, line)) {
        stringstream ss(line);
        double x, y;
        if (ss >> x){
        char comma;
        if (ss >> comma && comma == ',' && ss >> y){
            naru_points.push_back({x, y});
        } else{
                        cerr << "Could not parse: " << line << endl;
        }
        }
    }
    naruPointsFile.close();
    
    double xmin = naru_points[0].first;
    double xmax = naru_points[0].first;
    double ymin = naru_points[0].second;
    double ymax = naru_points[0].second;

    for (auto p : naru_points) {
        xmin = min(xmin, p.first);
        xmax = max(xmax, p.first);
        ymin = min(ymin, p.second);
        ymax = max(ymax, p.second);
    }

    double padding = 10.0;

    ofstream file("Naru_tiling_test.svg");
    // ofstream file("Naru_tiling.svg");
    
if (!file.is_open()) {
    cerr << "Could not create SVG file!" << endl;
    return 1;
}
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
        << "viewBox=\""
         << -300 << " "
         << -300 << " "
         << 600 << " "
         << 600 << "\">\n";
    file << "<g transform=\"scale(1,-1)\">\n";
    file << "<g fill=\"#996600\" stroke=\"#996600\">\n";
    for (auto p : naru_points) {
        point = complex<double>(p.first,p.second);
    for (int k = 0; k <2 ; k++){
        for (int k = 0; k <2 ; k++){
            for (int k = 0; k <2 ; k++){
                double newx = point.real();
                double newy = point.imag();
                xmin = min(xmin, newx);
                xmax = max(xmax, newx);
                ymin = min(ymin, newy);
                ymax = max(ymax, newy);
                // double imageHeight = abs(z);

                // double imageWidth = imageHeight * width / height;
                // double angle =  arg(z)* 180.0 / M_PI;
                // cout << angle << "\n";        
                // file << "<image href=\"naru.png\" "
                // << "x=\"" <<  newx - imageWidth / 2 << "\" "
                // << "y=\"" << newy - imageHeight / 2 << "\" "
                // << "width=\"" << imageWidth << "\" "
                // << "height=\"" << imageHeight << "\" "
                // << "opacity=\"" << opacity << "\" "
                // << "transform=\"rotate(" << 90+angle << " " << newx << " " << newy << ")\"/>\n";
        file << "<circle cx=\""  << newx
        << "\" cy=\"" << newy
        << "\" r=\"" << 0.1 << "\"/>\n";
                point = conjugate(point);
                }
            point = inversion(point);
            }
        point = reflection(point);
    }    
            }
    cout << "viewBox = "
     << xmin-padding << " "
     << -ymax-padding << " "
     << xmax-xmin+2*padding << " "
     << ymax-ymin+2*padding << endl;
    file << "</g>\n";
    file << "</g>\n";
    file << "</svg>\n";
    file.close();
    
}