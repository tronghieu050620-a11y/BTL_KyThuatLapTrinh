#ifndef NGHIEPVU_H
#define NGHIEPVU_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "cautruc.h"
#include "tienich.h"
#include <cstdlib>

using namespace std;

// --- Dinh nghia cac con tro toan cuc thuc te o day ---
NodeSanPham* headSanPham = NULL;
NodeKhachHang* headKhachHang = NULL;
NodeHoaDon* headHoaDon = NULL;

// ==========================================
// 6. CAC HAM DOC/GHI FILE TEXT (Muc 2.2.2)
// ==========================================

// --- PHAN 1: DOC/GHI FILE SAN PHAM ---
void docFileSanPham() {
    ifstream file("sanpham.txt");
    if (!file.is_open()) return; 

    string dong;
    while (getline(file, dong)) {
        if (dong.empty()) continue;
        
        stringstream ss(dong);
        string ma, ten, dv, giaStr;
        
        getline(ss, ma, '|');
        getline(ss, ten, '|');
        getline(ss, dv, '|');
        getline(ss, giaStr, '|');
        
		double gia = atof(giaStr.c_str());

        // Tao Node moi va chen vao cuoi danh sach lien ket San Pham
        NodeSanPham* moi = new NodeSanPham();
        moi->data.maSP = ma;
        moi->data.tenSP = ten;
        moi->data.donVi = dv;
        moi->data.donGia = gia;
        moi->next = NULL;

        if (headSanPham == NULL) {
            headSanPham = moi;
        } else {
            NodeSanPham* tam = headSanPham;
            while (tam->next != NULL) {
                tam = tam->next;
            }
            tam->next = moi;
        }
    }
    file.close();
}

void ghiFileSanPham() {
    ofstream file("sanpham.txt");
    if (!file.is_open()) return;

    NodeSanPham* tam = headSanPham;
    while (tam != NULL) {
        file << tam->data.maSP << "|"
             << tam->data.tenSP << "|"
             << tam->data.donVi << "|"
             << tam->data.donGia << "\n";
        tam = tam->next;
    }
    file.close();
}

// --- PHAN 2: DOC/GHI FILE KHACH HANG ---
void docFileKhachHang() {
    ifstream file("khachhang.txt");
    if (!file.is_open()) return;

    string dong;
    while (getline(file, dong)) {
        if (dong.empty()) continue;

        stringstream ss(dong);
        string ma, ten, dt;

        getline(ss, ma, '|');
        getline(ss, ten, '|');
        getline(ss, dt, '|');

        // Tao Node moi va chen vao cuoi danh sach liên ket Khach Hang
        NodeKhachHang* moi = new NodeKhachHang();
        moi->data.maKH = ma;
        moi->data.tenKH = ten;
        moi->data.sdt = dt;
        moi->next = NULL;

        if (headKhachHang == NULL) {
            headKhachHang = moi;
        } else {
            NodeKhachHang* tam = headKhachHang;
            while (tam->next != NULL) {
                tam = tam->next;
            }
            tam->next = moi;
        }
    }
    file.close();
}

void ghiFileKhachHang() {
    ofstream file("khachhang.txt");
    if (!file.is_open()) return;

    NodeKhachHang* tam = headKhachHang;
    while (tam != NULL) {
        file << tam->data.maKH << "|"
             << tam->data.tenKH << "|"
             << tam->data.sdt << "\n";
        tam = tam->next;
    }
    file.close();
}

// --- PHAN 3: DOC FILE HOA DON (MASTER - DETAIL) ---
void docFileHoaDon() {
    ifstream fileHD("hoadon.txt");
    if (!fileHD.is_open()) return;

    string dongHD;
    while (getline(fileHD, dongHD)) {
        if (dongHD.empty()) continue;

        stringstream ss(dongHD);
        string maHD, ngayLap, maKH, chietKhauStr, tongTienStr;

        getline(ss, maHD, '|');
        getline(ss, ngayLap, '|');
        getline(ss, maKH, '|');
        getline(ss, chietKhauStr, '|');
        getline(ss, tongTienStr, '|');

        // Ep kieu chuoi sang so bang stringstream an toan
        double ck = 0, tongTien = 0;
        stringstream(chietKhauStr) >> ck;
        stringstream(tongTienStr) >> tongTien;

        // Tao Node Master Hoa Don
        NodeHoaDon* hdMoi = new NodeHoaDon();
        hdMoi->data.maHD = maHD;
        hdMoi->data.ngayLap = ngayLap;
        hdMoi->data.maKH = maKH;
        hdMoi->data.chietKhau = ck;
        hdMoi->data.tongTienPhaiTra = tongTien;
        hdMoi->data.danhSachChiTietHead = NULL; // Tuyen tinh detail se doc sau
        hdMoi->next = NULL;

        // Chen vao cuoi danh sach headHoaDon
        if (headHoaDon == NULL) {
            headHoaDon = hdMoi;
        } else {
            NodeHoaDon* tamHD = headHoaDon;
            while (tamHD->next != NULL) {
                tamHD = tamHD->next;
            }
            tamHD->next = hdMoi;
        }
    }
    fileHD.close();

    // --- DOC TIEP FILE CHI TIET HOA DON DE NOI VAO MASTER ---
    ifstream fileCT("chitiethoadon.txt");
    if (!fileCT.is_open()) return;

    string dongCT;
    while (getline(fileCT, dongCT)) {
        if (dongCT.empty()) continue;

        stringstream ss(dongCT);
        string maHD, maSP, slStr, giaStr, thanhTienStr;

        getline(ss, maHD, '|');
        getline(ss, maSP, '|');
        getline(ss, slStr, '|');
        getline(ss, giaStr, '|');
        getline(ss, thanhTienStr, '|');

        int sl = 0; double gia = 0, tt = 0;
        stringstream(slStr) >> sl;
        stringstream(giaStr) >> gia;
        stringstream(thanhTienStr) >> tt;

        // Tim dung Node Hoa Don Master tren RAM de noi Detail vao
        NodeHoaDon* tamHD = headHoaDon;
        while (tamHD != NULL) {
            if (tamHD->data.maHD == maHD) {
                NodeChiTiet* ctMoi = new NodeChiTiet();
                ctMoi->data.maSP = maSP;
                ctMoi->data.soLuong = sl;
                ctMoi->data.donGiaBan = gia;
                ctMoi->data.thanhTien = tt;
                ctMoi->next = NULL;

                // Chen vao cuoi danh sach detail cua hoa don nay
                if (tamHD->data.danhSachChiTietHead == NULL) {
                    tamHD->data.danhSachChiTietHead = ctMoi;
                } else {
                    NodeChiTiet* pCT = tamHD->data.danhSachChiTietHead;
                    while (pCT->next != NULL) {
                        pCT = pCT->next;
                    }
                    pCT->next = ctMoi;
                }
                break;
            }
            tamHD = tamHD->next;
        }
    }
    fileCT.close();
}

// ==========================================
// 7. CAC HAM QUAN LY SAN PHAM (Muc 2.3.2 -> 2.3.5)
// ==========================================

// Ham kiem tra trung ma san pham (Tra ve True neu da ton tai)
bool kiemTraTrungMaSP(string ma) {
    NodeSanPham* tam = headSanPham;
    while (tam != NULL) {
        if (tam->data.maSP == ma) return true;
        tam = tam->next;
    }
    return false;
}

// Ham xem danh sach san pham hien tai tren RAM
void xemDanhSachSanPham() {
    cout << "\n--- DANH SACH SAN PHAM CO SAN ---" << endl;
    if (headSanPham == NULL) {
        cout << "Danh sach trong!" << endl;
        return;
    }
    
    // In tieu de bang dinh dang ngay ngan
    cout << left << setw(10) << "Ma SP" 
         << setw(25) << "Ten San Pham" 
         << setw(15) << "Don Vi" 
         << setw(15) << "Don Gia" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    NodeSanPham* tam = headSanPham;
    while (tam != NULL) {
        cout << left << setw(10) << tam->data.maSP 
             << setw(25) << tam->data.tenSP 
             << setw(15) << tam->data.donVi 
             << fixed << setprecision(0) << setw(15) << tam->data.donGia << endl;
        tam = tam->next;
    }
}

// Ham them san pham moi tu ban phim (Muc 2.3.3)
void themSanPham() {
    cout << "\n--- THEM SAN PHAM MOI ---" << endl;
    string ma = nhapChuoi("Nhap ma san pham: ");
    
    if (kiemTraTrungMaSP(ma)) {
        cout << "Loi: Ma san pham nay da ton tai trong he thong!" << endl;
        return;
    }
    
    string ten = nhapChuoi("Nhap ten san pham: ");
    string dv = nhapChuoi("Nhap don vi tinh: ");
    double gia = nhapSoThuc("Nhap don gia: ");
    
    // Tao Node moi
    NodeSanPham* moi = new NodeSanPham();
    moi->data.maSP = ma;
    moi->data.tenSP = ten;
    moi->data.donVi = dv;
    moi->data.donGia = gia;
    moi->next = NULL;
    
    // Chen vao cuoi danh sach lien ket
    if (headSanPham == NULL) {
        headSanPham = moi;
    } else {
        NodeSanPham* tam = headSanPham;
        while (tam->next != NULL) {
            tam = tam->next;
        }
        tam->next = moi;
    }
    cout << "Da them san pham thanh cong tren RAM!" << endl;
}

// Ham xoa san pham khoi danh sach (Muc 2.3.4)
void xoaSanPham() {
    cout << "\n--- XOA SAN PHAM ---" << endl;
    if (headSanPham == NULL) {
        cout << "Danh sach trong, khong co gi de xoa!" << endl;
        return;
    }
    
    string ma = nhapChuoi("Nhap ma san pham can xoa: ");
    
    NodeSanPham* tam = headSanPham;
    NodeSanPham* truoc = NULL;
    
    // Duyet tim vi tri Node can xoa
    while (tam != NULL && tam->data.maSP != ma) {
        truoc = tam;
        tam = tam->next;
    }
    
    if (tam == NULL) {
        cout << "Loi: Khong tim thay ma san pham nay!" << endl;
        return;
    }
    
    // Co lap va ngat lien ket Node
    if (truoc == NULL) { // Xoa Node dau tien 
        headSanPham = headSanPham->next;
    } else {
        truoc->next = tam->next;
    }
    
    delete tam; // Giai phong vung nho dong
    cout << "Da xoa san pham khoi RAM!" << endl;
}

// Ham sua thong tin san pham (Muc 2.3.5)
void suaSanPham() {
    cout << "\n--- SUA THONG TIN SAN PHAM ---" << endl;
    if (headSanPham == NULL) {
        cout << "Danh sach trong!" << endl;
        return;
    }
    
    string ma = nhapChuoi("Nhap ma san pham can sua: ");
    
    NodeSanPham* tam = headSanPham;
    while (tam != NULL) {
        if (tam->data.maSP == ma) {
            cout << "Thong tin cu - Ten: " << tam->data.tenSP << ", Don vi: " << tam->data.donVi << ", Gia: " << tam->data.donGia << endl;
            
            string tenMoi = nhapChuoi("Nhap ten moi: ");
            string dvMoi = nhapChuoi("Nhap don vi tinh moi: ");
            double giaMoi = nhapSoThuc("Nhap don gia moi: ");
            
            tam->data.tenSP = tenMoi;
            tam->data.donVi = dvMoi;
            tam->data.donGia = giaMoi;
            
            cout << "Da cap nhat thong tin san pham tren RAM!" << endl;
            return; // Thoat ham khi sua xong
        }
        tam = tam->next; 
    }
    // Chay het vong lap khong return chung to khong tim thay ma
    cout << "Loi: Khong tim thay ma san pham nay!" << endl;
}

// ==========================================
// 8. CAC HAM QUAN LY KHACH HANG (Muc 2.3.6 -> 2.3.9)
// ==========================================

// Ham kiem tra trung ma khach hang (Tra ve True neu da ton tai)
bool kiemTraTrungMaKH(string ma) {
    NodeKhachHang* tam = headKhachHang;
    while (tam != NULL) {
        if (tam->data.maKH == ma) return true;
        tam = tam->next;
    }
    return false;
}

// Ham xem danh sach khach hang hien tai tren RAM
void xemDanhSachKhachHang() {
    cout << "\n--- DANH SACH KHACH HANG THAN THIET ---" << endl;
    if (headKhachHang == NULL) {
        cout << "Danh sach trong!" << endl;
        return;
    }
    
    // In tieu de bang can le ngan nap
    cout << left << setw(15) << "Ma KH" 
         << setw(25) << "Ho Va Ten" 
         << setw(15) << "So Dien Thoai" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    NodeKhachHang* tam = headKhachHang;
    while (tam != NULL) {
        cout << left << setw(15) << tam->data.maKH 
             << setw(25) << tam->data.tenKH 
             << setw(15) << tam->data.sdt << endl;
        tam = tam->next;
    }
}

// Ham them khach hang moi (Muc 2.3.7)
void themKhachHang() {
    cout << "\n--- THEM KHACH HANG MOI ---" << endl;
    string ma = nhapChuoi("Nhap ma khach hang: ");
    
    if (kiemTraTrungMaKH(ma)) {
        cout << "Loi: Ma khach hang nay da ton tai trong he thong!" << endl;
        return;
    }
    
    string ten = nhapChuoi("Nhap ho ten khach hang: ");
    string dt = nhapChuoi("Nhap so dien thoai: ");
    
    // Tao Node moi
    NodeKhachHang* moi = new NodeKhachHang();
    moi->data.maKH = ma;
    moi->data.tenKH = ten;
    moi->data.sdt = dt;
    moi->next = NULL;
    
    // Chen vao cuoi danh sach lien ket khach hang
    if (headKhachHang == NULL) {
        headKhachHang = moi;
    } else {
        NodeKhachHang* tam = headKhachHang;
        while (tam->next != NULL) {
            tam = tam->next;
        }
        tam->next = moi;
    }
    cout << "Da them khach hang thanh cong tren RAM!" << endl;
}

// Ham xoa khach hang khoi danh sach (Muc 2.3.8)
void xoaKhachHang() {
    cout << "\n--- XOA KHACH HANG ---" << endl;
    if (headKhachHang == NULL) {
        cout << "Danh sach trong, khong co gi de xoa!" << endl;
        return;
    }
    
    string ma = nhapChuoi("Nhap ma khach hang can xoa: ");
    
    NodeKhachHang* tam = headKhachHang;
    NodeKhachHang* truoc = NULL;
    
    while (tam != NULL && tam->data.maKH != ma) {
        truoc = tam;
        tam = tam->next;
    }
    
    if (tam == NULL) {
        cout << "Loi: Khong tim thay ma khach hang nay!" << endl;
        return;
    }
    
    if (truoc == NULL) { // Xoa Node dau (Head)
        headKhachHang = headKhachHang->next;
    } else {
        truoc->next = tam->next;
    }
    
    delete tam; // Giai phong bo nho
    cout << "Da xoa khach hang khoi RAM!" << endl;
}

// Ham sua thong tin khach hang (Muc 2.3.9)
void suaKhachHang() {
    cout << "\n--- SUA THONG TIN KHACH HANG ---" << endl;
    if (headKhachHang == NULL) {
        cout << "Danh sach trong!" << endl;
        return;
    }
    
    string ma = nhapChuoi("Nhap ma khach hang can sua: ");
    
    NodeKhachHang* tam = headKhachHang;
    while (tam != NULL) {
        if (tam->data.maKH == ma) {
            cout << "Thong tin cu - Ten: " << tam->data.tenKH << ", SDT: " << tam->data.sdt << endl;
            tam->data.tenKH = nhapChuoi("Nhap ho ten moi: ");
            tam->data.sdt = nhapChuoi("Nhap so dien thoai moi: ");
            cout << "Da cap nhat thong tin khach hang tren RAM!" << endl;
            return;
        }
        tam = tam->next;
    }
    cout << "Loi: Khong tim thay ma khach hang nay!" << endl;
}

// ==========================================
// 9. NGHIEP VU HOA DON & BAO CAO THONG KE (Muc 2.3.10 -> 2.3.14)
// ==========================================

// Ham tim kiem xem ma khach hang co ton tai tren RAM khong (Phuc vu lap hoa don)
bool timKhachHangTheoMa(string ma) {
    NodeKhachHang* tam = headKhachHang;
    while (tam != NULL) {
        if (tam->data.maKH == ma) return true;
        tam = tam->next;
    }
    return false;
}

// Ham truy van con tro den san pham trong kho de lay ten, don gia
NodeSanPham* timSanPhamTheoMa(string ma) {
    NodeSanPham* tam = headSanPham;
    while (tam != NULL) {
        if (tam->data.maSP == ma) return tam;
        tam = tam->next;
    }
    return NULL;
}

// Ham lap hoa don ban hang moi (Master-Detail)
void lapHoaDon() {
    cout << "\n--- LAP HOA DON BAN HANG MOI ---" << endl;
    string maKH = nhapChuoi("Nhap ma khach hang mua hang: ");
    if (!timKhachHangTheoMa(maKH)) {
        cout << "Loi: Ma khach hang khong ton tai! Vui long them khach hang truoc." << endl;
        return;
    }

    string maHD = nhapChuoi("Nhap ma hoa don moi: ");
    string ngay = nhapChuoi("Nhap ngay lap (YYYY-MM-DD): ");

    // Khoi tao Master Node cho Hoa don
    NodeHoaDon* hdMoi = new NodeHoaDon();
    hdMoi->data.maHD = maHD;
    hdMoi->data.ngayLap = ngay;
    hdMoi->data.maKH = maKH;
    hdMoi->data.danhSachChiTietHead = NULL; // Khoi dau danh sach mua hang trong
    hdMoi->next = NULL;

    double tongTienHang = 0;

    // Vong lap nhap cac dong hang con (Detail Node)
    while (true) {
        cout << "\n(Nhap '0' o Ma SP de dung mua hang)" << endl;
        string maSP = nhapChuoi("Nhap ma san pham khach mua: ");
        if (maSP == "0") break;

        NodeSanPham* spKho = timSanPhamTheoMa(maSP);
        if (spKho == NULL) {
            cout << "Loi: Ma san pham nay khong ton tai trong danh muc!" << endl;
            continue;
        }

        int sl = nhapSoNguyen("Nhap so luong mua: ");

        // Kiem tra xem san pham nay da duoc chon trong hoa don nay chua (Cong don neu co)
        NodeChiTiet* ctTam = hdMoi->data.danhSachChiTietHead;
        bool daTrung = false;
        while (ctTam != NULL) {
            if (ctTam->data.maSP == maSP) {
                ctTam->data.soLuong += sl;
                ctTam->data.thanhTien = ctTam->data.soLuong * ctTam->data.donGiaBan;
                tongTienHang += (sl * spKho->data.donGia);
                daTrung = true;
                break;
            }
            ctTam = ctTam->next;
        }

        if (daTrung) continue;

        // Neu chua co, tao Detail Node moi
        NodeChiTiet* ctMoi = new NodeChiTiet();
        ctMoi->data.maSP = maSP;
        ctMoi->data.soLuong = sl;
        ctMoi->data.donGiaBan = spKho->data.donGia;
        ctMoi->data.thanhTien = sl * spKho->data.donGia;
        ctMoi->next = NULL;

        // Chen vao danh sach Detail con
        if (hdMoi->data.danhSachChiTietHead == NULL) {
            hdMoi->data.danhSachChiTietHead = ctMoi;
        } else {
            NodeChiTiet* p = hdMoi->data.danhSachChiTietHead;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next = ctMoi;
        }
        tongTienHang += ctMoi->data.thanhTien;
    }

    if (hdMoi->data.danhSachChiTietHead == NULL) {
        cout << "Huy hoa don vi khong co mat hang nao duoc chon!" << endl;
        delete hdMoi;
        return;
    }

    // Tinh toan tai chinh cho Hoa don Master
    double ckPhanTram = nhapSoThuc("Nhap muc chiet khau hoan gia (%): ");
    hdMoi->data.chietKhau = ckPhanTram;
    hdMoi->data.tongTienTruocThue = tongTienHang * (1.0 - (ckPhanTram / 100.0));
    hdMoi->data.vat = hdMoi->data.tongTienTruocThue * 0.1; // Thue VAT 10%
    hdMoi->data.tongTienPhaiTra = hdMoi->data.tongTienTruocThue + hdMoi->data.vat;

    // Chen Hoa don vao Danh sach Master tren RAM
    if (headHoaDon == NULL) {
        headHoaDon = hdMoi;
    } else {
        NodeHoaDon* pHD = headHoaDon;
        while (pHD->next != NULL) {
            pHD = pHD->next;
        }
        pHD->next = hdMoi;
    }

    // In thong tin hoa don ra man hinh Console de chup anh kiem thu
    cout << "\n==============================================" << endl;
    cout << "               HOA DON BAN LE                 " << endl;
    cout << "==============================================" << endl;
    cout << "Ma HD: " << hdMoi->data.maHD << " | Ngay lap: " << hdMoi->data.ngayLap << endl;
    cout << "Ma Khach Hang: " << hdMoi->data.maKH << endl;
    cout << "----------------------------------------------" << endl;
    cout << left << setw(10) << "Ma SP" << setw(10) << "SL" << setw(12) << "Don Gia" << setw(12) << "Thanh Tien" << endl;
    
    NodeChiTiet* pIn = hdMoi->data.danhSachChiTietHead;
    while (pIn != NULL) {
        cout << left << setw(10) << pIn->data.maSP 
             << setw(10) << pIn->data.soLuong 
             << fixed << setprecision(0) << setw(12) << pIn->data.donGiaBan 
             << setw(12) << pIn->data.thanhTien << endl;
        pIn = pIn->next;
    }
    cout << "----------------------------------------------" << endl;
    cout << "Tong tien hang chua thue:  " << tongTienHang << endl;
    cout << "Chiet khau nhan duoc:      " << ckPhanTram << "%" << endl;
    cout << "Thue VAT (10%):            " << hdMoi->data.vat << endl;
    cout << "TONG TIEN KHANH TRA:       " << hdMoi->data.tongTienPhaiTra << endl;
    cout << "==============================================" << endl;
    cout << "Da lap va luu tam hoa don thanh con tren RAM!" << endl;
}

// Ham dong bo ghi du lieu ra file hoadon.txt va chitiethoadon.txt
void ghiFileHoaDon() {
    ofstream fileMaster("hoadon.txt");
    ofstream fileDetail("chitiethoadon.txt");
    if (!fileMaster.is_open() || !fileDetail.is_open()) return;

    NodeHoaDon* tamHD = headHoaDon;
    while (tamHD != NULL) {
        // Ghi thong tin Master
        fileMaster << tamHD->data.maHD << "|"
                   << tamHD->data.ngayLap << "|"
                   << tamHD->data.maKH << "|"
                   << tamHD->data.chietKhau << "|"
                   << tamHD->data.tongTienPhaiTra << "\n";

        // Ghi cac dong thong tin Detail tuong ung
        NodeChiTiet* tamCT = tamHD->data.danhSachChiTietHead;
        while (tamCT != NULL) {
            fileDetail << tamHD->data.maHD << "|"
                       << tamCT->data.maSP << "|"
                       << tamCT->data.soLuong << "|"
                       << tamCT->data.donGiaBan << "|"
                       << tamCT->data.thanhTien << "\n";
            tamCT = tamCT->next;
        }
        tamHD = tamHD->next;
    }
    fileMaster.close();
    fileDetail.close();
}

// Ham thong ke doanh thu theo ngay/thang (Muc 2.3.14)
void thongKeDoanhThu() {
    cout << "\n--- THONG KE DOANH THU ---" << endl;
    string thoiGian = nhapChuoi("Nhap ngay hoac thang can xem (vi du '2026-06-21' hoac '2026-06'): ");
    
    double tongDoanhThu = 0;
    int demHD = 0;
    
    NodeHoaDon* tam = headHoaDon;
    while (tam != NULL) {
        // Kiem tra xem chuoi thoi gian nguoi dung nhap co nam trong chuoi ngayLap khong
        if (tam->data.ngayLap.find(thoiGian) != string::npos) {
            tongDoanhThu += tam->data.tongTienPhaiTra;
            demHD++;
        }
        tam = tam->next;
    }
    cout << "Ket qua: Tim thay " << demHD << " hoa don hop le." << endl;
    cout << "Tong doanh thu thu duoc trong ky: " << fixed << setprecision(0) << tongDoanhThu << " VND" << endl;
}

// Struct tam dung cho thong ke Top 10 mat hang ban chay nhat
struct ThongKeSanPham {
    string maSP;
    int tongSoLuong;
};

// Ham thong ke Top 10 san pham ban chay nhat dung thuat toan Bubble Sort tu viet
void thongKeTop10BestSellers() {
    cout << "\n--- TOP 10 MAT HANG BAN CHAY NHAT TRONG KY ---" << endl;
    
    // 1. Dem xem co bao nhieu san pham trong kho de tao mang tinh tam thoi
    int soLuongSPGoc = 0;
    NodeSanPham* pSP = headSanPham;
    while (pSP != NULL) {
        soLuongSPGoc++;
        pSP = pSP->next;
    }
    
    if (soLuongSPGoc == 0) {
        cout << "Chua co san pham nao trong danh muc!" << endl;
        return;
    }

    // Khoi tao mang tinh tam thoi bang cap phat dong de luu tong so luong ban
    ThongKeSanPham* mangTK = new ThongKeSanPham[soLuongSPGoc];
    pSP = headSanPham;
    for (int i = 0; i < soLuongSPGoc; i++) {
        mangTK[i].maSP = pSP->data.maSP;
        mangTK[i].tongSoLuong = 0;
        pSP = pSP->next;
    }

    // 2. Duyet tat ca hoa don de gom cum so luong ban vao mang tam
    NodeHoaDon* tamHD = headHoaDon;
    while (tamHD != NULL) {
        NodeChiTiet* tamCT = tamHD->data.danhSachChiTietHead;
        while (tamCT != NULL) {
            for (int i = 0; i < soLuongSPGoc; i++) {
                if (mangTK[i].maSP == tamCT->data.maSP) {
                    mangTK[i].tongSoLuong += tamCT->data.soLuong;
                    break;
                }
            }
            tamCT = tamCT->next;
        }
        tamHD = tamHD->next;
    }

    // 3. Giai thuat sap xep noi bot (Bubble Sort) tu viet de xep giam dan so luong ban
    for (int i = 0; i < soLuongSPGoc - 1; i++) {
        for (int j = 0; j < soLuongSPGoc - i - 1; j++) {
            if (mangTK[j].tongSoLuong < mangTK[j + 1].tongSoLuong) {
                // Hoan vi phan tu
                ThongKeSanPham temp = mangTK[j];
                mangTK[j] = mangTK[j + 1];
                mangTK[j + 1] = temp;
            }
        }
    }

    // 4. In ra toi da 10 san pham dung dau bang
    cout << left << setw(10) << "Hang" << setw(15) << "Ma SP" << setw(25) << "Ten San Pham" << setw(15) << "SL Ban Duoc" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    int hienThi = (soLuongSPGoc < 10) ? soLuongSPGoc : 10;
    int hang = 1;
    for (int i = 0; i < hienThi; i++) {
        if (mangTK[i].tongSoLuong > 0) { // Chi hien thi nhung san pham thuc su co doanh so
            NodeSanPham* sp = timSanPhamTheoMa(mangTK[i].maSP);
            string ten = (sp != NULL) ? sp->data.tenSP : "An danh";
            cout << left << setw(10) << hang
                 << setw(15) << mangTK[i].maSP
                 << setw(25) << ten
                 << setw(15) << mangTK[i].tongSoLuong << endl;
            hang++;
        }
    }
    if (hang == 1) {
        cout << "Chua co du lieu ban hang nao duoc ghi nhan trong ky!" << endl;
    }

    delete[] mangTK; // Giai phong mang cap phat dong sau khi thong ke xong
}


#endif
