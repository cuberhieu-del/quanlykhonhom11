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


    int dequeueback(int soluongcanxoa)
    {
        int daxoa = 0;

        while (!empty() && soluongcanxoa > 0)
        {
            if (rearnode->soluong <= soluongcanxoa)
            {
                int sl = popback();

                daxoa += sl;
                soluongcanxoa -= sl;
            }
            else
            {
                rearnode->soluong -= soluongcanxoa;
                daxoa += soluongcanxoa;
                soluongcanxoa = 0;
            }
        }

        return daxoa;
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


    int popback()
    {
        if (empty())
            return 0;

        int sl = rearnode->soluong;

        if (frontnode == rearnode)
        {
            delete frontnode;
            frontnode = rearnode = nullptr;
            return sl;
        }

        lohang *cur = frontnode;

        while (cur->next != rearnode)
        {
            cur = cur->next;
        }

        delete rearnode;
        rearnode = cur;
        rearnode->next = nullptr;

        return sl;
    }


    void pushfront(int sl, int hsd)
    {
        lohang *node = new lohang{sl, hsd, frontnode};

        if (empty())
        {
            frontnode = rearnode = node;
        }
        else
        {
            frontnode = node;
        }
    }
};
