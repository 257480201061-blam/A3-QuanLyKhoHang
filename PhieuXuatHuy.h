#ifndef PHIEU_XUAT_HUY_H
#define PHIEU_XUAT_HUY_H

#include "Phieu.h" //keo lop cha Phieu vao de PhieuXuatHuy kế thừa
#include "Kho.h"   //keo lop kho vao de goi cac ham lay va tru ton kho
#include "LoiKho.h"
#include <iostream>
#include <string>

class PhieuXuatHuy : public Phieu
{ // khai bao lop PhieuXuatHuy ke thua cong khai tu lop Phieu
private:
    std::string maMatHang; // luu ma cua mat hang bi xuat huy
    int soLuongHuy;        // luu so luong hang can huy
    std::string lyDoHuy;   // luu ly do huy
    Kho *kho;              // con tro chi toi doi tuong Kho hien tai de lam viec truc tiep tren du lieu kho that (kh tao ban sao)

public:
    PhieuXuatHuy(const std::string &maPhieu, // const std::string& de truyen chuoi nhanh, tiet kiem bo nho va kh lam thay doi du lieu goc
                 const std::string &ngayLap,
                 const std::string &maMH,
                 int soLuong,
                 const std::string &lyDo,
                 Kho *k)
        : Phieu(maPhieu, ngayLap),
          maMatHang(maMH),
          soLuongHuy(soLuong),
          lyDoHuy(lyDo),
          kho(k)
    {
    }

    bool kiemTraHopLe() override
    {
        if (soLuongHuy <= 0)
        {
            throw LoiKho("So luong xuat huy phai lon hon 0!");
        }
        if (lyDoHuy.empty())
        {
            throw LoiKho("Ly do xuat huy khong duoc de trong!");
        }
        if (kho == nullptr)
        {
            throw LoiKho ("Khong tim thay du lieu kho!");
        }
        int tonHienTai = kho->layTonKho(maMatHang);
        if (tonHienTai < soLuongHuy)
        {
            throw LoiKho("So luong ton kho khong du de xuat huy! Hien con: " + std::to_string(tonHienTai));
        }
        return true;
    }

    void capNhatTon() override
    {
        kho->truTonKho(maMatHang, soLuongHuy);
    }

    void ghiNhatKy() override
    {
        std::string noiDung = "[XUAT HUY] Ma phieu: " + maPhieu +
                              " | Ngay: " + ngayLap +
                              " | MH: " + maMatHang +
                              " | SL: " + std::to_string(soLuongHuy) +
                              " | Ly do: " + lyDoHuy;
        std::cout << "Da luu nhat ki: " << noiDung << std::endl;
    }

    void hienThi() const override
    {
        std::cout << "Phieu Xuat Huy [" << maPhieu << "] - MH: "
                  << maMatHang
                  << " | SL: " << soLuongHuy << " | Ly do: "
                  << lyDoHuy << std::endl;
    }
};
#endif