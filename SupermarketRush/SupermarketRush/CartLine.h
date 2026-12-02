#pragma once

struct CartLine
{
    int productId;
    int quantity;

    CartLine(int pid = 0, int qty = 0)
        : productId(pid), quantity(qty)
    {
    }
};