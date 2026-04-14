// Copyright (c) 2024 ACM Class, SJTU

#ifndef SRC_HPP
#define SRC_HPP

#include <vector>
#include <algorithm>

namespace sjtu {

class BuddyAllocator {
private:
    int ram_size;
    int min_block_size;
    std::vector<int> max_free;
    std::vector<bool> is_allocated;

    int get_node_size(int curr) {
        int msb = 31 - __builtin_clz(curr);
        return ram_size >> msb;
    }

    void update_node(int curr) {
        if (is_allocated[curr]) {
            max_free[curr] = 0;
            return;
        }
        int curr_size = get_node_size(curr);
        if (curr_size == min_block_size) {
            max_free[curr] = curr_size;
        } else {
            int left = 2 * curr;
            int right = 2 * curr + 1;
            if (max_free[left] == curr_size / 2 && max_free[right] == curr_size / 2) {
                max_free[curr] = curr_size;
            } else {
                max_free[curr] = std::max(max_free[left], max_free[right]);
            }
        }
    }

    void update_ancestors(int curr) {
        while (curr > 0) {
            update_node(curr);
            curr /= 2;
        }
    }

public:
    BuddyAllocator(int ram_size, int min_block_size) 
        : ram_size(ram_size), min_block_size(min_block_size) {
        int leaves = ram_size / min_block_size;
        int tree_size = 2 * leaves;
        max_free.assign(tree_size, 0);
        is_allocated.assign(tree_size, false);
        
        for (int i = tree_size - 1; i >= 1; --i) {
            update_node(i);
        }
    }

    int malloc(int size) {
        if (max_free[1] < size) return -1;
        
        int curr = 1;
        int curr_addr = 0;
        int curr_size = ram_size;
        
        while (curr_size > size) {
            int left = 2 * curr;
            int right = 2 * curr + 1;
            int left_size = curr_size / 2;
            
            if (max_free[left] >= size) {
                curr = left;
                curr_size = left_size;
            } else {
                curr = right;
                curr_addr += left_size;
                curr_size = left_size;
            }
        }
        
        is_allocated[curr] = true;
        update_ancestors(curr);
        
        return curr_addr;
    }

    int malloc_at(int addr, int size) {
        int curr = 1;
        int curr_addr = 0;
        int curr_size = ram_size;
        
        while (curr_size > size) {
            if (is_allocated[curr]) return -1;
            
            int left_size = curr_size / 2;
            if (addr < curr_addr + left_size) {
                curr = 2 * curr;
                curr_size = left_size;
            } else {
                curr = 2 * curr + 1;
                curr_addr += left_size;
                curr_size = left_size;
            }
        }
        
        if (curr_addr != addr) return -1;
        if (is_allocated[curr]) return -1;
        if (max_free[curr] != size) return -1;
        
        is_allocated[curr] = true;
        update_ancestors(curr);
        
        return addr;
    }

    void free_at(int addr, int size) {
        int curr = 1;
        int curr_addr = 0;
        int curr_size = ram_size;
        
        while (curr_size > size) {
            int left_size = curr_size / 2;
            if (addr < curr_addr + left_size) {
                curr = 2 * curr;
                curr_size = left_size;
            } else {
                curr = 2 * curr + 1;
                curr_addr += left_size;
                curr_size = left_size;
            }
        }
        
        is_allocated[curr] = false;
        update_ancestors(curr);
    }
};

} // namespace sjtu

#endif // SRC_HPP