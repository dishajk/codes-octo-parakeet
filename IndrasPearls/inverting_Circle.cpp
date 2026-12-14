// inkscape inverting_in_a_circle_2.svg --export-type=png --export-width=2048 --export-background-opacity=0 --export-filename=inverting_in_a_circle_2.png

#include <iostream>

#include <complex>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;

complex<double> centre(-100.0, -100.0);
double radius = 400.0;

complex<double> inversion(complex<double> z)
{
    return centre + pow(radius,2)/(conj(z-centre));
}

int main(){
    complex<double> point; 
    complex<double> z(0.5*sqrt(3)/2, 0.5/2.0);

    vector<pair<double, double>> naru_points;
    ifstream naruPointsFile("naru_points_all.csv");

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

    double padding = 20.0;

    ofstream file("inverting_in_a_circle_2.svg");
    
if (!file.is_open()) {
    cerr << "Could not create SVG file!" << endl;
    return 1;
}
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
        << "viewBox=\""
         << -17 << " "
         << -696 << " "
         << 671 << " "
         << 707 << "\">\n";
    file << "<g transform=\"scale(1,-1)\">\n";
    file << "<circle r=\""
    << radius <<
    "\" cx=\""
    << centre.real() <<
    "\" cy=\""
    << centre.imag() <<"\" fill=\"none\" stroke=\"#990066\" stroke-width=\"3\" />\n";
    file << "<g fill=\"#996600\" stroke=\"#996600\">\n";
    for (auto p : naru_points) {
        point = complex<double>(p.first,p.second);
    for (int k = 0; k <2 ; k++){
                double newx = point.real();
                double newy = point.imag();
                xmin = min(xmin, newx);
                xmax = max(xmax, newx);
                ymin = min(ymin, newy);
                ymax = max(ymax, newy);
        
        if (abs(point) < radius){
            file << "<circle cx=\""  << newx
        << "\" cy=\"" << newy
        << "\" r=\"" << 1 << "\"/>\n";
        } else if (abs(point) < 1.5 *radius ) {
            file << "<circle cx=\""  << newx
        << "\" cy=\"" << newy
        << "\" r=\"" << 2 << "\"/>\n";
        } else {
            file << "<circle cx=\""  << newx
        << "\" cy=\"" << newy
        << "\" r=\"" << 4 << "\"/>\n";
        }
// file << "<line x1=\"" << centre.real() << "\" y1=\"" << centre.imag() << "\" x2=\"" << inversion(point).real() << "\" y2=\"" << inversion(point).imag() << "\" style=\"stroke:red;stroke-width:0.5\" />";
        point = inversion(point);
                }
            }
    cout << "viewBox = "
     << (xmin-padding) << " "
     << -ymax-padding << " "
     << xmax-xmin+2*padding << " "
     << ymax-ymin+2*padding << endl;
    file << "</g>\n";
    file << "</g>\n";
    file << "</svg>\n";
    file.close();
    
}