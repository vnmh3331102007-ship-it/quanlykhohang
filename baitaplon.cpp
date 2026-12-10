
#include "cautruc.h"
#include "queuelohang.h"
#include "palletstack.h"
#include "undostack.h"
#include "lichsudoublylist.h"
#include "mathangnhomloaihang.h"
#include "quanlykho.h"
#include <vector>

using namespace std;
string nhapChuoi(const string &loiNhac, bool choPhepRong = false)
{
    while (true)
    {
        cout << loiNhac;
        string s;
        if (!getline(cin, s))
        {
            cout << "\nKet thuc nhap lieu. Tam biet!\n";
            exit(0);
        }
        size_t a = s.find_first_not_of(" \t\r");
        if (a == string::npos)
            s.clear();
        else
            s = s.substr(a, s.find_last_not_of(" \t\r") - a + 1);
        if (choPhepRong || !s.empty())
            return s;
        cout << "Khong duoc de trong. Vui long nhap lai!\n";
    }
}

bool docSo(const string &s, int &n)
{
    istringstream in(s);
    char du;
    return (in >> n) && !(in >> du);
}

int nhapSo(const string &loiNhac, int minVal, int maxVal = INT_MAX)
{
    while (true)
    {
        int n;
        if (docSo(nhapChuoi(loiNhac), n) && n >= minVal && n <= maxVal)
            return n;
        cout << "Vui long nhap so nguyen trong khoang " << minVal << " - " << maxVal << ".\n";
    }
}

string chonKho(const string &loiNhac)
{
    cout << "\n1. KHO_A   2. KHO_B   3. KHO_C   4. KHO_D\n";
    const string tenKho[] = {"KHO_A", "KHO_B", "KHO_C", "KHO_D"};
    return tenKho[nhapSo(loiNhac, 1, 4) - 1];
}

void inMatHang(const mathang *mh)
{
    if (!mh)
    {
        cout << "Khong tim thay mat hang. Kiem tra lai thong tin!\n";
        return;
    }
    cout << "Ma hang: " << mh->mahang << "\nLoai hang: " << mh->loaihang
         << "\nTen hang: " << mh->tenhang << "\nTong ton kho: " << mh->tongtonkho << "\n";
}

// Mang con tro chi lam bo dem cho Quick Sort va Binary Search cua nhom.
vector<mathang *> layDanhSach(quanlykho &kho)
{
    vector<mathang *> a(64);
    while (true)
    {
        int n = kho.laymangdasapxep(a.data(), static_cast<int>(a.size()));
        if (n < static_cast<int>(a.size()))
        {
            a.resize(n);
            return a;
        }
        if (a.size() > static_cast<size_t>(INT_MAX / 2))
            throw runtime_error("Danh sach qua lon.");
        a.resize(a.size() * 2);
    }
}

// Kiem tra CSV truoc khi goi ham docfildecsv co san.
// Chi nhan NHAP/XUAT; DIEU_CHUYEN chua co logic ton kho tung kho.
bool kiemTraCSV(const string &path)
{
    ifstream f(path);
    string line;
    if (!f || !getline(f, line))
    {
        cout << "Khong mo duoc file hoac file rong.\n";
        return false;
    }
    int dong = 1;
    while (getline(f, line))
    {
        ++dong;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        istringstream in(line + ",");
        vector<string> c;
        string field;
        while (getline(in, field, ','))
            c.push_back(field);
        int sl, hsd, day, ke, tang;
        bool ok = c.size() == 11;
        if (ok)
        {
            ok = !c[0].empty() && !c[1].empty() &&
                 (c[2] == "NHAP" || c[2] == "XUAT") &&
                 docSo(c[3], sl) && sl > 0 && docSo(c[4], hsd) && hsd >= 0 &&
                 docSo(c[5], day) && day >= 0 && day <= 9 &&
                 docSo(c[6], ke) && ke >= 0 && ke <= 9 &&
                 docSo(c[7], tang) && tang >= 0 && tang <= 4;
            if (ok && c[2] == "NHAP")
                ok = c[9] == "KHO_A" || c[9] == "KHO_B" || c[9] == "KHO_C" || c[9] == "KHO_D";
        }
        if (!ok || line.find('"') != string::npos)
        {
            cout << "CSV khong hop le tai dong " << dong
                 << ". Chi ho tro 11 cot, NHAP/XUAT, khong co dau ngoac kep.\n";
            return false;
        }
    }
    return true;
}

void inMenu()
{
    cout << "\n======================================================\n"
         << "            HE THONG QUAN LY KHO HANG - DSA\n"
         << "======================================================\n"
         << "  1. Nhap hang vao kho (Queue + Hash Table)\n"
         << "  2. Xuat hang theo FIFO\n"
         << "  3. Xem ton kho theo nhom hang\n"
         << "  4. Tim mat hang theo loai va ten\n"
         << "  5. Tim mat hang theo ma (Hash Table)\n"
         << "  6. Sap xep danh sach theo ma (Quick Sort)\n"
         << "  7. Tim ma hang (Binary Search)\n"
         << "  8. Xep pallet len chong (Push)\n"
         << "  9. Lay pallet tren cung (Pop - LIFO)\n"
         << " 10. Xem chong pallet\n"
         << " 11. Xem so do vi tri luu tru\n"
         << " 12. Canh bao ton kho thap / sap het han\n"
         << " 13. Xem giao dich gan nhat\n"
         << " 14. Xem toan bo lich su giao dich\n"
         << " 15. Hoan tac phieu gan nhat (ban thu nghiem)\n"
         << " 16. Tim duong dieu chuyen ngan nhat (Dijkstra)\n"
         << " 17. Nhap giao dich tu file CSV\n"
         << " 18. Huong dan su dung\n"
         << "  0. Thoat chuong trinh\n"
         << "======================================================\n";
}

void huongDan()
{
    cout << "\n=== HUONG DAN SU DUNG ===\n"
         << "- Nhap so tu 0 den 18 de chon chuc nang.\n"
         << "- Nen dung ten khong dau, viet nhat quan (VD: Thuc_pham, Sua hop).\n"
         << "- Ma hang do he thong tu sinh, xem o muc 3.\n"
         << "- Han su dung: so ngay con lai luc nhap, 0 = khong theo doi HSD.\n"
         << "  Ban cai dat hien tai khong tu giam HSD theo ngay thuc te.\n"
         << "- Vi tri: day 0-9, ke 0-9, tang 0-4.\n"
         << "- Ton kho la tong cua ca 4 kho, chua tach theo tung kho.\n"
         << "- Muc 15 chi mo phong hoan tac so luong, chua khoi phuc dung lo/vi tri/pallet.\n"
         << "- Muc 16 chi tim lo trinh, khong thay doi ton kho.\n"
         << "- Muc 17 doc CSV 11 cot, chi NHAP/XUAT; doc lai file se lap giao dich.\n"
         << "- Du lieu luu trong RAM, se mat khi thoat.\n";
}

int main()
{
    quanlykho kho;
    cout << "Chao mung ban den voi he thong quan ly kho hang!\n";
    cout << "Kho ban dau rong. Chon muc 1 de nhap hang, muc 17 de nap CSV mau.\n";
    huongDan();
    while (true)
    {
        inMenu();
        int chon = nhapSo("Moi ban chon chuc nang: ", 0, 18);
        try
        {
            switch (chon)
            {
            case 1:
            {
                cout << "\n=== NHAP HANG VAO KHO ===\n";
                string loai = nhapChuoi("Nhap loai hang: ");
                string ten = nhapChuoi("Nhap ten mat hang: ");
                mathang *mh = kho.timmathang(loai, ten);
                if (mh && mh->tongtonkho == INT_MAX)
                {
                    cout << "Ton kho da dat gioi han so nguyen.\n";
                    break;
                }
                int sl = nhapSo("Nhap so luong: ", 1, mh ? INT_MAX - mh->tongtonkho : INT_MAX);
                int hsd = nhapSo("So ngay con lai cua HSD (0 = khong theo doi): ", 0);
                string tenkho = chonKho("Chon kho nhap (1-4): ");
                int day = nhapSo("Nhap day (0-9): ", 0, 9);
                int ke = nhapSo("Nhap ke (0-9): ", 0, 9);
                int tang = nhapSo("Nhap tang (0-4): ", 0, 4);
                string pallet = nhapChuoi("Nhap ma pallet (Enter neu khong co): ", true);
                kho.nhapkho(loai, ten, sl, hsd, tenkho, day, ke, tang, pallet);
                break;
            }
            case 2:
            {
                cout << "\n=== XUAT HANG FIFO ===\n";
                string loai = nhapChuoi("Nhap loai hang: ");
                string ten = nhapChuoi("Nhap ten mat hang: ");
                int sl = nhapSo("Nhap so luong can xuat: ", 1);
                kho.xuatkho(loai, ten, sl);
                break;
            }
            case 3:
                cout << "\n=== TON KHO THEO NHOM ===\n";
                if (layDanhSach(kho).empty())
                    cout << "Chua co mat hang.\n";
                else
                    kho.intonkhotheonhom();
                break;
            case 4:
            {
                string loai = nhapChuoi("Nhap dung loai hang da dang ky: ");
                string ten = nhapChuoi("Nhap dung ten mat hang: ");
                inMatHang(kho.timmathang(loai, ten));
                break;
            }
            case 5:
                inMatHang(kho.timTheomaHangHash(nhapChuoi("Nhap ma hang (xem muc 3): ")));
                break;
            case 6:
            {
                auto a = layDanhSach(kho);
                cout << "\n=== DANH SACH SAP XEP TANG DAN THEO MA ===\n";
                if (a.empty())
                    cout << "Chua co mat hang.\n";
                for (size_t i = 0; i < a.size(); ++i)
                    cout << i + 1 << ". " << a[i]->mahang << " | " << a[i]->loaihang
                         << " | " << a[i]->tenhang << " | Ton: " << a[i]->tongtonkho << '\n';
                break;
            }
            case 7:
            {
                string ma = nhapChuoi("Nhap ma hang can tim: ");
                auto a = layDanhSach(kho);
                int i = kho.binarysearchtheoma(a.data(), static_cast<int>(a.size()), ma);
                inMatHang(i == -1 ? nullptr : a[i]);
                break;
            }
            case 8:
                kho.thempallet(nhapChuoi("Nhap ma pallet can xep: "));
                break;
            case 9:
                kho.layPalletTrenCung();
                break;
            case 10:
                kho.xemchongpallet(nhapSo("Nhap so pallet tren cung muon xem: ", 1));
                break;
            case 11:
            {
                string tenkho = chonKho("Chon kho muon xem (1-4): ");
                kho.inSoDoDay(tenkho, nhapSo("Nhap day muon xem (0-9): ", 0, 9));
                break;
            }
            case 12:
            {
                int ton = nhapSo("Canh bao neu ton kho nho hon (VD 100): ", 0);
                int hsd = nhapSo("Canh bao neu HSD con toi da bao nhieu ngay (VD 15): ", 0);
                kho.kiemtracanhbao(ton, hsd);
                cout << "Da kiem tra xong. Neu khong co dong canh bao, khong co hang thoa nguong.\n";
                break;
            }
            case 13:
                kho.xemLichSuGanNhat(nhapSo("Nhap so giao dich gan nhat muon xem: ", 1));
                break;
            case 14:
                kho.xemToanBoLichSu();
                break;
            case 15:
                cout << "Luu y: chi mo phong hoan tac so luong, chua dam bao FIFO/HSD/vi tri/pallet.\n";
                if (nhapSo("Tiep tuc? (1 = co, 0 = huy): ", 0, 1))
                {
                    if (kho.hoantacphieugannhat())
                        cout << "Da thuc hien hoan tac theo cai dat hien tai.\n";
                    else
                        cout << "Khong co giao dich de hoan tac.\n";
                }
                break;
            case 16:
            {
                string nguon = chonKho("Chon kho nguon: ");
                string dich = chonKho("Chon kho dich: ");
                string lotrinh;
                int d = kho.dijkstra(nguon, dich, lotrinh);
                if (d < 0 || d == 999999)
                    cout << "Khong tim thay lo trinh.\n";
                else
                    cout << "Lo trinh ngan nhat: " << lotrinh << "\nTong trong so: " << d << '\n';
                cout << "Chi tinh duong di, chua thuc hien dieu chuyen hang.\n";
                break;
            }
            case 17:
            {
                cout << "CSV 11 cot: loaihang,tenhang,loaigd,soluong,hsd,day,ke,tang,khonguon,khodich,mapallet\n"
                     << "Chi ho tro NHAP/XUAT. Moi lan nap se cong them giao dich.\n";
                string file = nhapChuoi("Nhap duong dan CSV (Enter = dulieu_mau.csv): ", true);
                if (file.empty())
                    file = "dulieu_mau.csv";
                if (kiemTraCSV(file) && nhapSo("Nap vao du lieu hien tai? (1 = co, 0 = huy): ", 0, 1))
                {
                    kho.docfildecsv(file);
                    cout << "Da doc CSV. Xem thong bao tung giao dich o tren.\n";
                }
                break;
            }
            case 18:
                huongDan();
                break;
            case 0:
                cout << "Cam on ban da su dung chuong trinh. Du lieu RAM khong duoc luu lai.\n";
                return 0;
            }
        }
        catch (const exception &e)
        {
            cout << "Khong the thuc hien thao tac: " << e.what() << '\n';
        }
    }
}
