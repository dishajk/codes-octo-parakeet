// inkscape spiralNaru_continuous_galaxy.svg --export-type=png --export-width=1024 --export-background-opacity=0 --export-filename=spiralNaru_continuous_galaxy.png
// inkscape spiralNaru_continuous_test.svg --export-type=pdf --export-background-opacity=0 --export-filename=spiralNaru_continuous_test.pdf
// pdftoppm -png spiralNaru_continuous_test.pdf spiralNaru_continuous_test
// magick -density 300 spiralNaru_continuous_test.pdf -transparent white spiralNaru_continuous_test.png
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
    // complex<double> a(0.8*sqrt(3)/2.0, 0.8/2.0);
    complex<double> a(1.0, 0.4);
    complex<double> newa; 
    complex<double> point; 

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
    // ofstream file("spiralNaru_continuous.svg");
    ofstream file("spiralNaru_continuous_galaxy.svg");
    if (!file.is_open()) {
    cerr << "Could not create SVG file!" << endl;
    return 1;
}
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
         << "viewBox=\""
         << -600 << " "
         << -500 << " "
         << 900 << " "
         << 1250 << "\">\n";
//     cout << "xmin = " << xmin << endl;
// cout << "xmax = " << xmax << endl;
// cout << "ymin = " << ymin << endl;
// cout << "ymax = " << ymax << endl;

// cout << "width = " << xmax - xmin << endl;
// cout << "height = " << ymax - ymin << endl;

    file << "<g transform=\"scale(1,-1)\">\n";
    file << "<g fill=\"#996600\" stroke=\"#996600\">\n";

    for (auto p : naru_points) {
        point = complex<double>(p.first,p.second);
    for (int k = 100; k > -100; k--){
        double t = static_cast<double>(k)/10;
        newa = point * polar (pow(abs(a),t), t*arg(a));
        double newx = newa.real();
        double newy = newa.imag();
        xmin = min(xmin, newx);
        xmax = max(xmax, newx);
        ymin = min(ymin, newy);
        ymax = max(ymax, newy);
        // if (k < -50){
        // file << "<circle cx=\""  << newx
        // << "\" cy=\"" << newy
        // << "\" r=\"" << -6. - 0.14 *k << "\"/>\n";
        // }else{
        file << "<circle cx=\""  << newx
        << "\" cy=\"" << newy
        << "\" r=\"" << 0.3 + 0.002 * k << "\"/>\n";
        // }
    }
    }
cout << "viewBox = "
     << xmin-padding << " "
     << -ymax-padding << " "
     << xmax-xmin+2*padding << " "
     << ymax-ymin+2*padding << endl;

// for (int k = 100; k > -100; k--)
    // {
    //     double t = static_cast<double>(k)/10;
    //     newa = polar(pow(abs(a),t), t*arg(a));
    //     double newx = newa.real();
    //     double newy = newa.imag();
    //     double imageHeight = abs(newa);

    //     double imageWidth = imageHeight * width / height;
    //     double angle = - arg(newa)* 180.0 / M_PI;
    //     file << "<image href=\"naru.png\" "
    //     << "x=\"" <<  newx - imageWidth / 2 << "\" "
    //     << "y=\"" << newy - imageHeight / 2 << "\" "
    //     << "width=\"" << imageWidth << "\" "
    //     << "height=\"" << imageHeight << "\" "
    //     << "opacity=\"" << opacity << "\" "
    //     << "transform=\"rotate(" << 90-angle  << " " << newx << " " << newy << ")\"/>\n";
    // }
    // file << "<rect x=\"100\" y=\"-1000\" "
    //  << "width=\"500\" height=\"500\" "
    //  << "fill=\"red\"/>\n";
    file << "</g>\n";
    file << "</g>\n";
    file << "</svg>\n";
    file.close();
    if (!file) {
    cerr << "Error writing SVG!" << endl;
    return 1;
}
}