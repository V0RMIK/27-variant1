#include <iostream>
#include <cmath>
using namespace std;

double dist(double x1, double y1, double z1, double x2, double y2, double z2) {
    return sqrt((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1) + (z2-z1)*(z2-z1));
}

int main() {
    int n;
    cout << "Количество повстанцев: ";
    cin >> n;

    int  ids[100];
    double x[100], y[100], z[100];
    bool vis[100] = {};

    cout << "Номера повстанцев: ";
    for (int i = 0; i < n; i++) cin >> ids[i];
    cout << "Координаты X: ";
    for (int i = 0; i < n; i++) cin >> x[i];
    cout << "Координаты Y: ";
    for (int i = 0; i < n; i++) cin >> y[i];
    cout << "Координаты Z: ";
    for (int i = 0; i < n; i++) cin >> z[i];

    double cx, cy, cz;
    cout << "Координаты Сокола Тысячелетия (x y z): ";
    cin >> cx >> cy >> cz;

    cout << "\nПорядок облёта: ";
    for (int step = 0; step < n; step++) {
        int near = -1;
        double minD = 1e18;
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                double d = dist(cx, cy, cz, x[i], y[i], z[i]);
                if (d < minD) { minD = d; near = i; }
            }
        }
        vis[near] = true;
        cout << ids[near];
        if (step < n - 1) cout << " -> ";
        cx = x[near]; cy = y[near]; cz = z[near];
    }
    cout << endl;
    return 0;
}
