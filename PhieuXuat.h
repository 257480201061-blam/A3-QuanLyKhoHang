#ifndef PHIEU_XUAT_H
#define PHIEU_XUAT_H

#include "Phieu.h"  //lop cha cua Chi can ke thua
#include "Kho.h"    //lop kho cua Uyen can ktra va tru ton kho
#include "LoiKho.h" //bao loi dung khi dung chung cua nhom
#include <iostream>
#include <string>

class PhieuXuat : public Phieu
{        // lop phieuxuat ke thua toan bo tu lop cha Phieu
private: // thong tin rieeng cua phieu xuat ban, khong cho ben ngoai tu y sua
    std::string maMatHang;
    int soLuongXuat;
    std::string khachHang;
    Kho *kho; // con tro chi toi kho hang that cua Uyen, de khi minh tru hang thi slg trong kho cung bi tru theo

public:                                   // cho phép cac file khác gọi được hàm bên dưới
    PhieuXuat(const std::string &maPhieu, // chay tu dong moi khi tao phieu xuat moi
              const std::string &ngayLap,
              const std::string &maMH,
              int soLuong,
              const std::string &khach,
              Kho *k)
        : Phieu(maPhieu, ngayLap),
          maMatHang(maMH),
          soLuongXuat(soLuong),
          khachHang(khach),
          kho(k)
    {
    }

    // 1.ktra hop le truoc khi xuat
    bool kiemTraHopLe() override
    { // override de ghi de len ham ao cua lop cha
        if (soLuongXuat <= 0)
        {
            throw LoiKho("So luong xuat ban phai lon hon 0!");
        }
        if (kho == nullptr)
        {
            throw LoiKho("Khong tim thay du lieu kho!");
        }
        int tonHienTai = kho->layTonKho(maMatHang);
        if (tonHienTai < soLuongXuat)
        {
            throw LoiKho("So luong ton kho khong du de xuat ban! Hien con: " // bao loi cho menu bat dau lai de chuong trinh khong dung
                         + std::to_string(tonHienTai));
        }
        return true; // neu qua het 3 dkien thi tra ve true
    }

    // 2.tru ton kho (chi chay khi phan 1 tra ve true)
    void capNhatTon() override
    {
        kho->truTonKho(maMatHang, soLuongXuat);
    }

    // 3.Ghi nhat ki
    void ghiNhatKy() override
    {
        std::string noiDung = "[XUAT HOA DON] Ma phieu: " + maPhieu +
                              " | Ngay: " + ngayLap +
                              " | MH: " + maMatHang +
                              " | SL: " + std::to_string(soLuongXuat) +
                              " | KH: " + khachHang;
        std::cout << "Da luu nhat ki: " << noiDung << std::endl;
    }

    // 4.hien thi va dong file
    void hienThi() const override
    { // in thong tin phieu ra man hinh  (const: chi doc kh in)
        std::cout << "Phieu Xuat Ban [" << maPhieu << "] - MH: " << maMatHang
                  << " | SL: " << soLuongXuat << " | Khach: " << khachHang << std::endl;
    }
};

#endif 