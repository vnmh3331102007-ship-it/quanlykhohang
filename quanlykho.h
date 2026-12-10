#pragma once
#include "cautruc.h"
#include "palletstack.h"
#include "undostack.h"
#include "lichsudoublylist.h"
#include "mathangnhomloaihang.h"
class quanlykho
{
private:
    nhomloaihang *headloaihang;
    palletstack chongpallet;
    undostack lichsuundo;
    lichsudoublylist danhsachlichsu;
    static const int sokho = 4;
    string vitrikho[sokho][10][10][5];
    static const int inf = 999999;
    string tencackho[sokho];
    int bandokho[sokho][sokho];
    string taotientoloaihang(const string &loaihang)
    {
        string pre = "";
        bool laykitutiep = true;
        for (size_t i = 0; i < loaihang.length(); i++)
        {
            char c = loaihang[i];
            if (c == '_' || c == ' ')
            {
                laykitutiep = true;
            }
            else if (laykitutiep)
            {
                if (c >= 'a' && c <= 'z')
                    c = c - 'a' + 'A';
                pre += c;
                laykitutiep = false;
            }
        }
        return pre.empty() ? "XX" : pre;
    }
    int hashtenhang(const string &tenhang)
    {
        unsigned int h = 0;
        for (size_t i = 0; i < tenhang.length(); i++)
        {
            h = (h * 31 + (unsigned char)tenhang[i]) % nhomloaihang::hash_size;
        }
        return (int)h;
    }
    string dinhdangmahang(const string &tiento, int bucketidx, int stttrongbucket)
    {
        string bstr = (bucketidx < 10 ? "0" : "") + to_string(bucketidx);
        return tiento + "-" + bstr + "-" + to_string(stttrongbucket);
    }
    int laychisokho(const string &tenkho) const
    {
        for (int i = 0; i < sokho; i++)
        {
            if (tencackho[i] == tenkho)
                return i;
        }
        return -1;
    }
    void merge(mathang *arr[], int left, int mid, int right)
    {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        mathang **L = new mathang *[n1];
        mathang **R = new mathang *[n2];
        for (int i = 0; i < n1; i++)
            L[i] = arr[left + i];
        for (int j = 0; j < n2; j++)
            R[j] = arr[mid + 1 + j];
        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2)
        {
            if (L[i]->mahang <= R[j]->mahang)
            {
                arr[k++] = L[i++];
            }
            else
            {
                arr[k++] = R[j++];
            }
        }
        while (i < n1)
            arr[k++] = L[i++];
        while (j < n2)
            arr[k++] = R[j++];
        delete[] L;
        delete[] R;
    }
    void mergeSort(mathang *arr[], int left, int right)
    {
        if (left < right)
        {
            int mid = left + (right - left) / 2;
            mergeSort(arr, left, mid);
            mergeSort(arr, mid + 1, right);
            merge(arr, left, mid, right);
        }
    }

public:
    quanlykho() : headloaihang(nullptr)
    {
        for (int kidx = 0; kidx < sokho; kidx++)
            for (int d = 0; d < 10; d++)
                for (int k = 0; k < 10; k++)
                    for (int t = 0; t < 5; t++)
                        vitrikho[sokho][k][t][d] = "TRONG";
        tencackho[0] = "KHO_A";
        tencackho[1] = "KHO_B";
        tencackho[2] = "KHO_C";
        tencackho[3] = "KHO_D";
        int initgraph[sokho][sokho] = {
            {0, 10, 25, 30},
            {10, 0, 12, 15},
            {25, 12, 0, 8},
            {30, 15, 8, 0}};
        for (int i = 0; i < sokho; i++)
            for (int j = 0; j < sokho; j++)
                bandokho[i][j] = initgraph[i][j];
    }
    nhomloaihang *layhoactaonhomloai(const string &loaihang)
    {
        nhomloaihang *cur = headloaihang;
        while (cur != nullptr)
        {
            if (cur->tenloai == loaihang)
                return cur;
            cur = cur->next;
        }
        nhomloaihang *nhommoi = new nhomloaihang(loaihang, taotientoloaihang(loaihang));
        nhommoi->next = headloaihang;
        headloaihang = nhommoi;
        return nhommoi;
    }
    mathang *themhoaclaymathang(const string &loaihang, const string &tenhang)
    {
        nhomloaihang *nhom = layhoactaonhomloai(loaihang);
        int bucket = hashtenhang(tenhang);
        int countinbucket = 0;
        mathang *cur = nhom->hashtable[bucket];
        while (cur != nullptr)
        {
            if (cur->tenhang == tenhang)
                return cur;
            countinbucket++;
            cur = cur->next;
        }
        string matusinh = dinhdangmahang(nhom->tiento, bucket, countinbucket);
        mathang *mh = new mathang(matusinh, loaihang, tenhang);
        mh->next = nhom->hashtable[bucket];
        nhom->hashtable[bucket] = mh;
        return mh;
    }
    mathang *timmathang(const string &loaihang, const string &tenhang)
    {
        nhomloaihang *nhom = headloaihang;
        while (nhom != nullptr)
        {
            if (nhom->tenloai == loaihang)
            {
                int bucket = hashtenhang(tenhang);
                mathang *cur = nhom->hashtable[bucket];
                while (cur != nullptr)
                {
                    if (cur->tenhang == tenhang)
                        return cur;
                    cur = cur->next;
                }
                return nullptr;
            }
            nhom = nhom->next;
        }
        return nullptr;
    }
    mathang *timtheotiento(const string &tiento, const string &tenhang)
    {
        int bucket = hashtenhang(tenhang);
        nhomloaihang *nhom = headloaihang;
        while (nhom != nullptr)
        {
            if (nhom->tiento == tiento)
            {
                mathang *cur = nhom->hashtable[bucket];
                while (cur != nullptr)
                {
                    if (cur->tenhang == tenhang)
                        return cur;
                    cur = cur->next;
                }
                return nullptr;
            }
            nhom = nhom->next;
        }
        return nullptr;
    }
    void
    docfildecsv(const string &filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cout << "Khong mo duoc file:" << filename << "\n";
            return;
        }

        string line;
        getline(file, line);
        while (getline(file, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string cols[12];
            int colcount = 0;
            while (colcount < 12 && getline(ss, cols[colcount], ','))
            {
                colcount++;
            }
            if (colcount < 11)
                continue;
            string loaihang = cols[0];
            string tenhang = cols[1];
            string loaigd = cols[2];
            int soluong = stoi(cols[3]);
            int hsd = stoi(cols[4]);
            int day = stoi(cols[5]);
            int ke = stoi(cols[6]);
            int tang = stoi(cols[7]);
            string khonguon = cols[8];
            string khodich = cols[9];
            string mapallet = cols[10];
            giaodich gd{" CHUA CO", loaihang, tenhang, loaigd, soluong, hsd};
            if (loaigd == "NHAP")
            {
                nhapkho(loaihang, tenhang, soluong, hsd, khodich, day, ke, tang, mapallet);
            }
            else if (loaigd == "XUAT")
            {
                xuatkho(loaihang, tenhang, soluong);
            }
            else if (loaigd == "DIEU_CHUYEN")
            {
                mathang *mh = timmathang(loaihang, tenhang);
                if (mh != nullptr)
                {
                    gd.mahang = mh->mahang;
                    int idxkhodich = laychisokho(khodich);
                    if (idxkhodich != -1 && day >= 0 && day < 10 && ke >= 0 && ke < 10 && tang >= 0 && tang < 5)
                    {
                        vitrikho[idxkhodich][day][ke][tang] = mh->mahang;
                    }
                }
                lichsuundo.push(gd);
                danhsachlichsu.pushback(gd);
            }
        }
        file.close();
    }
    void nhapkho(const string &loaihang, const string &tenhang, int soluong, int hsd, const string &tenkho, int day, int ke, int tang, const string &mapallet)
    {
        mathang *mh = themhoaclaymathang(loaihang, tenhang);
        mh->tongtonkho += soluong;
        mh->dslohang.enqueue(soluong, hsd);

        int idxkho = laychisokho(tenkho);
        if (idxkho != -1 && day >= 0 && day < 10 && ke >= 0 && ke < 10 && tang >= 0 && tang < 5)
        {
            vitrikho[idxkho][day][ke][tang] = mh->mahang;
        }
        if (!mapallet.empty())
        {
            chongpallet.push(mapallet);
        }

        giaodich gd{mh->mahang, loaihang, tenhang, "NHAP", soluong, hsd};
        lichsuundo.push(gd);
        danhsachlichsu.pushback(gd);
        cout << "-> Nhap kho thanh cong: " << mh->mahang << " (" << tenhang << ") | SL: " << soluong << "\n";
    }
    bool xuatkho(const string &loaihang, const string &tenhang, int soluong)
    {
        mathang *mh = timmathang(loaihang, tenhang);
        if (mh == nullptr)
        {
            cout << "-> Loi: Khong tim thay mat hang [" << tenhang << "] trong nhom [" << loaihang << "]!\n";
            return false;
        }
        if (mh->tongtonkho < soluong)
        {
            cout << "-> Loi: Ton kho khong du (Hien con: " << mh->tongtonkho << ", Can xuat: " << soluong << ")!\n";
            return false;
        }

        int thucXuat = mh->dslohang.dequeuefifo(soluong);
        mh->tongtonkho -= thucXuat;

        giaodich gd{mh->mahang, loaihang, tenhang, "XUAT", thucXuat, 0};
        lichsuundo.push(gd);
        danhsachlichsu.pushback(gd);
        cout << "-> Xuat kho thanh cong: " << mh->mahang << " (" << tenhang << ") | Da xuat: " << thucXuat << "\n";
        return true;
    }
    mathang *timTheomaHangHash(const string &mahang) const
    {
        size_t gach1 = mahang.find('-');
        if (gach1 == string::npos)
            return nullptr;
        size_t gach2 = mahang.find('-', gach1 + 1);
        if (gach2 == string::npos)
            return nullptr;

        string tienTo = mahang.substr(0, gach1);
        int bucket = stoi(mahang.substr(gach1 + 1, gach2 - gach1 - 1));
        if (bucket < 0 || bucket >= nhomloaihang::hash_size)
            return nullptr;
        nhomloaihang *nhom = headloaihang;
        while (nhom != nullptr)
        {
            if (nhom->tiento == tienTo)
            {
                mathang *curr = nhom->hashtable[bucket];
                while (curr != nullptr)
                {
                    if (curr->mahang == mahang)
                        return curr;
                    curr = curr->next;
                }
                return nullptr;
            }
            nhom = nhom->next;
        }
        return nullptr;
    }
    void thempallet(const string &mapallet)
    {
        chongpallet.push(mapallet);
        cout << "-> Da xep them pallet [" << mapallet << "] len dinh chong.\n";
    }

    void layPalletTrenCung()
    {
        if (chongpallet.empty())
        {
            cout << "-> Chong pallet dang rong, khong co gi de lay!\n";
            return;
        }
        string plt = chongpallet.pop();
        cout << "-> Da lay pallet tren cung ra khoi chong: " << plt << "\n";
    }

    void xemchongpallet(int soluongtop = 10)
    {
        chongpallet.hienthitop(soluongtop);
    }
    void xemLichSuGanNhat(int k = 10)
    {
        danhsachlichsu.ingiaodichcuoi(k);
    }

    void xemToanBoLichSu()
    {
        danhsachlichsu.intoanbolichsu();
    }
    int dijkstra(const string &khonguon, const string &khodich, string &chuoilotrinh)
    {
        int src = laychisokho(khonguon);
        int dest = laychisokho(khodich);
        if (src == -1 || dest == -1)
            return -1;
        int dist[sokho], parent[sokho];
        bool visited[sokho];
        for (int i = 0; i < sokho; i++)
        {
            dist[i] = inf;
            visited[i] = false;
            parent[i] = -1;
        }
        dist[src] = 0;
        for (int count = 0; count < sokho - 1; count++)
        {
            int u = -1, minD = inf;
            for (int i = 0; i < sokho; i++)
            {
                if (!visited[i] && dist[i] < minD)
                {
                    minD = dist[i];
                    u = i;
                }
            }
            if (u == -1)
                break;
            visited[u] = true;
            for (int v = 0; v < sokho; v++)
            {
                if (!visited[v] && bandokho[u][v] != inf && dist[u] + bandokho[u][v] < dist[v])
                {
                    dist[v] = dist[u] + bandokho[u][v];
                    parent[v] = u;
                }
            }
        }
        int path[sokho], plen = 0, cur = dest;
        while (cur != -1)
        {
            path[plen++] = cur;
            cur = parent[cur];
        }
        chuoilotrinh = "";
        for (int i = plen - 1; i >= 0; i--)
        {
            chuoilotrinh += tencackho[path[i]];
            if (i > 0)
                chuoilotrinh += "->";
        }
        return dist[dest];
    }
    int laymangdasapxep(mathang *outa[], int maxcap)
    {
        int n = 0;
        nhomloaihang *nhom = headloaihang;
        while (nhom != nullptr)
        {
            for (int i = 0; i < nhomloaihang::hash_size; i++)
            {
                mathang *cur = nhom->hashtable[i];
                while (cur != nullptr && n < maxcap)
                {
                    outa[n++] = cur;
                    cur = cur->next;
                }
            }
            nhom = nhom->next;
        }
        if (n > 1)
        {
            mergeSort(outa, 0, n - 1);
        }
        return n;
    }
    int binarysearchtheoma(mathang *a[], int n, const string &macantim)
    {
        int l = 0, r = n - 1;
        while (l <= r)
        {
            int m = l / 2 + r / 2;
            if (a[m]->mahang == macantim)
                return m;
            if (a[m]->mahang < macantim)
                l = m + 1;
            else
                r = m - 1;
        }
        return -1;
    }
    void kiemtracanhbao(int nguongtonthap = 100, int nguonhethanngay = 15)
    {
        cout << "\n=== CANH BAO TON KHO THAP VA SAP HET HAN===\n";
        nhomloaihang *nhom = headloaihang;
        while (nhom != nullptr)
        {
            for (int i = 0; i < nhomloaihang::hash_size; i++)
            {
                mathang *cur = nhom->hashtable[i];
                while (cur != nullptr)
                {
                    if (cur->tongtonkho < nguongtonthap)
                    {
                        cout << "[TON THAP]" << cur->mahang << "(" << cur->tenhang << ") -CON:" << cur->tongtonkho << "\n";
                    }
                    int slhethan = cur->dslohang.demsaphethan(nguonhethanngay);
                    if (slhethan > 0)
                    {
                        cout << "[HETHAN]" << cur->mahang << "(" << cur->tenhang << ")-CO" << slhethan << "SP HAN <=" << nguonhethanngay << " NGAY\n";
                    }
                    cur - cur->next;
                }
            }
            nhom = nhom->next;
        }
    }
    bool hoantacphieugannhat()
    {
        giaodich gd;
        if (!lichsuundo.pop(gd))
            return false;
        mathang *mh = timmathang(gd.loaihang, gd.tenhang);
        if (mh != nullptr)
        {
            if (gd.loaigd == "NHAP")
            {
                int datru = mh->dslohang.dequeuefifo(gd.soluong);
                mh->tongtonkho -= datru;
            }
            else if (gd.loaigd == "XUAT")
            {
                mh->tongtonkho += gd.soluong;
                mh->dslohang.enqueue(gd.soluong, gd.hansudung);
            }
        }
        danhsachlichsu.popback();
        return true;
    }
    void intonkhotheonhom()
    {
        nhomloaihang *nhom = headloaihang;
        while (nhom != nullptr)
        {
            cout << "\n[NHOM:" << nhom->tenloai << "| TIEN TO:" << nhom->tiento << "]\n";
            for (int i = 0; i < nhomloaihang::hash_size; i++)
            {
                mathang *cur = nhom->hashtable[i];
                while (cur != nullptr)
                {
                    cout << "-" << cur->mahang << "|" << cur->tenhang << "| TON:" << cur->tongtonkho << "\n";
                    cur = cur->next;
                }
            }
            nhom = nhom->next;
        }
    }
    void inSoDoDay(const string &tenkho, int day) const
    {
        int idxkho = laychisokho(tenkho);
        if (idxkho == -1)
        {
            cout << "Khong tim thay kho: " << tenkho << "\n";
            return;
        }
        if (day < 0 || day >= 10)
        {
            cout << "So day khong hop le (0 -> 9)!\n";
            return;
        }

        cout << "\n=== SO DO VI TRI LUU TRU [" << tencackho[idxkho] << " - DAY " << day << "] ===\n";
        for (int k = 0; k < 5; k++)
        {
            cout << "  Ke " << k << ": ";
            for (int t = 0; t < 5; t++)
            {
                cout << "[T" << t << ": " << vitrikho[idxkho][day][k][t] << "] ";
                cout << "\n";
            }
        }
    }
};