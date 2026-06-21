#ifndef TIENICH_H
#define TIENICH_H

#include <iostream>
#include <string>
using namespace std;

void chuanHoaSo() {
    cin.clear();
    cin.ignore(10000, '\n'); 
}

int nhapSoNguyen(string thongBao) {
    int n;
    while (true) {
        cout << thongBao;
        if (cin >> n && n >= 0) {
            cin.ignore(10000, '\n'); 
            return n;
        }
        cout << "Loi: Vui long nhap mot so nguyen khong am hop le!" << endl;
        chuanHoaSo();
    }
}

double nhapSoThuc(string thongBao) {
    double x;
    while (true) {
        cout << thongBao;
        if (cin >> x && x >= 0) {
            cin.ignore(10000, '\n');
            return x;
        }
        cout << "Loi: Vui long nhap mot so thuc khong am hop le!" << endl;
        chuanHoaSo();
    }
}

string nhapChuoi(string thongBao) {
    string s;
    // Xoa sach bo dem rac con sot lai tu cac lan nhap so truoc do
    cin.clear();
    
    while (true) {
        cout << thongBao;
        getline(cin, s);
        
        if (!s.empty()) {
            return s;
        }
        cout << "Loi: Thong tin nay khong duoc de trong! Vui long nhap lai." << endl;
    }
}

#endif
