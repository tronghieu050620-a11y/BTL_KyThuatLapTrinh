#ifndef CAUTRUC_H
#define CAUTRUC_H

#include <string>
using namespace std;

// Cau truc doi tuong San Pham
struct SanPham {
    string maSP;
    string tenSP;
    string donVi;
    double donGia;
};

struct NodeSanPham {
    SanPham data;
    NodeSanPham* next;
};

// Cau truc doi tuong Khach Hang
struct KhachHang {
    string maKH;
    string tenKH;
    string sdt;
};

struct NodeKhachHang {
    KhachHang data;
    NodeKhachHang* next;
};

// Cau truc Chi tiet hoa don (Detail)
struct ChiTietHoaDon {
    string maSP;
    int soLuong;
    double donGiaBan;
    double thanhTien;
};

struct NodeChiTiet {
    ChiTietHoaDon data;
    NodeChiTiet* next;
};

// Cau truc Hoa don (Master)
struct HoaDon {
    string maHD;
    string ngayLap;
    string maKH;
    double chietKhau;
    double tongTienTruocThue;
    double vat;
    double tongTienPhaiTra;
    NodeChiTiet* danhSachChiTietHead; 
};

struct NodeHoaDon {
    HoaDon data;
    NodeHoaDon* next;
};

// Khai bao cac con tro dau danh sach duoi dang bien toan cuc hop le
extern NodeSanPham* headSanPham;
extern NodeKhachHang* headKhachHang;
extern NodeHoaDon* headHoaDon;

#endif
