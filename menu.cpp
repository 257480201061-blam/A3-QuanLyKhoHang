
#include <iostream>
#include <iomanip>
#include <limits>
#include <ctime>
#include <sstream>
using namespace std;

void hienThiMenu() {
    cout << "QUAN LY KHO HANG\n";
    cout << "1. Xem ton kho theo mat hang\n";
    cout << "2. Canh bao hang ton kho thap\n";
    cout << "3. Canh bao hang sap het han\n";
    cout << "0. Thoat\n";
}

int nhapLuaChon() {
    int chon;
    while (true) {
        cout << "Nhap lua chon: ";
        if (cin >> chon) {
            return chon;
        }
		cout << "Du lieu khong hop le! Vui long nhap lai.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void xemTonKho(Kho& kho) {
    cout << "\nDANH SACH TON KHO\n";

    if (kho.dsMatHang.empty()) {
        cout << "Kho chua co mat hang!\n";
        return;
    }

    cout << left << setw(25) << "Ten mat hang"
         << setw(15) << "So luong ton" << endl;

    for (int i = 0; i < kho.dsMatHang.size(); i++) {
        cout << left << setw(25)
             << kho.dsMatHang[i].ten
             << setw(15)
             << kho.dsMatHang[i].tinhTon()
             << endl;
    }
}

void canhBaoTonThap(Kho& kho, int mucToiThieu) {
    cout << "\n CANH BAO TON KHO THAP \n";
    bool coCanhBao = false;
    for (int i = 0; i < kho.dsMatHang.size(); i++) {
        int ton = kho.dsMatHang[i].tinhTon();
        if (ton < mucToiThieu) {
            cout << "Mat hang: " << kho.dsMatHang[i].ten
                 << " | Ton kho: " << ton
                 << " | Muc toi thieu: " << mucToiThieu
                 << endl;
        coCanhBao = true;
        }
    }
    if (!coCanhBao) {
        cout << "Khong co mat hang ton kho thap!\n";
    }
}

bool chuyenNgay(string s, tm& ngay) {
    int nam, thang, ngayThang;
    char gach1, gach2;
    stringstream ss(s);
    ss >> nam >> gach1 >> thang >> gach2 >> ngayThang;
	if (ss.fail() || gach1 != '-' || gach2 != '-')
        return false;
    if (ss.peek() != EOF)
        return false;

    tm temp = {};
    temp.tm_year = nam - 1900;
    temp.tm_mon = thang - 1;
    temp.tm_mday = ngayThang;

    time_t t = mktime(&temp);

    if (t == -1)
        return false;

    tm* kiemTra = localtime(&t);

    if (kiemTra == NULL)
        return false;

    if (kiemTra->tm_year != nam - 1900 ||
        kiemTra->tm_mon != thang - 1 ||
        kiemTra->tm_mday != ngayThang)
        return false;

    ngay = temp;

    return true;
}

void canhBaoSapHetHan(Kho& kho, int N) {
    cout << "\nCANH BAO SAP HET HAN\n";
    time_t bayGio = time(NULL);
    tm* hienTai = localtime(&bayGio);
    if (hienTai == NULL) {
        cout << "Khong lay duoc ngay hien tai!\n";
        return;
    }

    tm homNay = *hienTai;

    homNay.tm_hour = 0;
    homNay.tm_min = 0;
    homNay.tm_sec = 0;

    time_t mocHomNay = mktime(&homNay);

    bool coCanhBao = false;
    for (int i = 0; i < kho.dsMatHang.size(); i++) {
        for (int j = 0; j < kho.dsMatHang[i].dsLo.size(); j++) {
        LoHang lo = kho.dsMatHang[i].dsLo[j];
        if (lo.soLuong <= 0)
                continue;
				tm ngayHetHan;
        if (!chuyenNgay(lo.hanDung, ngayHetHan)) {
                cout << "Ngay het han khong hop le: "
                     << lo.hanDung << endl;
                continue;
            }

            time_t mocHetHan = mktime(&ngayHetHan);

            int soNgay = (int)(
                difftime(mocHetHan, mocHomNay) / 86400.0 + 0.5
            );

            if (soNgay >= 0 && soNgay <= N) {
                cout << "Mat hang: " << kho.dsMatHang[i].ten
                     << " | So luong: " << lo.soLuong
                     << " | Han dung: " << lo.hanDung
                     << " | Con " << soNgay << " ngay\n";

                coCanhBao = true;
            }
        }
    }

    if (!coCanhBao) {
        cout << "Khong co hang sap het han trong "
             << N << " ngay toi!\n";
    }
}
void chayMenu(Kho& kho) {
    int chon;
	do {
        hienThiMenu();
        chon = nhapLuaChon();
        switch (chon) {
            case 1:
                xemTonKho(kho);
                break;
            case 2: {
                int muc;
                cout << "Nhap muc ton toi thieu: ";
                if (!(cin >> muc) || muc < 0) {
                    cout << "Muc ton khong hop le!\n";
                    cin.clear();
                    cin.ignore(
                        numeric_limits<streamsize>::max(), '\n'
                    );
                    break;
                }
                canhBaoTonThap(kho, muc);
                break;
            }
            case 3: {
                int N;
                cout << "Nhap so ngay canh bao: ";
                if (!(cin >> N) || N < 0) {
                    cout << "So ngay khong hop le!\n";
                    cin.clear();
                    cin.ignore(
                        numeric_limits<streamsize>::max(), '\n'
                    );
                    break;
                }
                canhBaoSapHetHan(kho, N);
                break;
            }
            case 0:
                cout << "Thoat menu!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}
