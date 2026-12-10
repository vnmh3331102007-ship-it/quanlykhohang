#pragma once
#include "cautruc.h"
class queuelohang
{
private:
    lohang *frontnode;
    lohang *rearnode;

public:
    queuelohang() : frontnode(nullptr), rearnode(nullptr) {}
    bool empty()
    {
        return frontnode == nullptr;
    }
    void enqueue(int sl, int hsd)
    {
        lohang *node = new lohang{sl, hsd, nullptr};
        if (empty())
        {
            frontnode = rearnode = node;
        }
        else
        {
            rearnode->next = node;
            rearnode = node;
        }
    }
    int dequeuefifo(int soluongcanxuat)
    {
        int daxuat = 0;
        while (!empty() && soluongcanxuat > 0)
        {
            if (frontnode->soluong <= soluongcanxuat)
            {
                daxuat += frontnode->soluong;
                soluongcanxuat -= frontnode->soluong;
                lohang *temp = frontnode;
                frontnode = frontnode->next;
                if (frontnode == nullptr)
                    rearnode = nullptr;
                delete temp;
            }
            else
            {
                frontnode->soluong -= soluongcanxuat;
                daxuat += soluongcanxuat;
                soluongcanxuat = 0;
            }
        }
        return daxuat;
    }
    int demsaphethan(int nguongngay)
    {
        int tong = 0;
        lohang *cur = frontnode;
        while (cur != nullptr)
        {
            if (cur->hansudung > 0 && cur->hansudung <= nguongngay)
            {
                tong += cur->soluong;
            }
            cur = cur->next;
        }
        return tong;
    }
};