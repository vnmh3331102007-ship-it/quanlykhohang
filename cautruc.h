#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;
struct lohang
{
    int soluong;
    int hansudung;
    lohang *next;
};
struct palletnode
{
    string mapallet;
    palletnode *next;
};
struct giaodich
{
    string mahang;
    string loaihang;
    string tenhang;
    string loaigd;
    int soluong;
    int hansudung;
};
struct undonode
{
    giaodich gd;
    undonode *next;
};
struct lichsunode
{
    giaodich gd;
    lichsunode *pre;
    lichsunode *next;
};