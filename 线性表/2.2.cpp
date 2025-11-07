#include <iostream>

#define MaxSize 100

typedef int DataTye;

typedef struct{
    DataTye data[MaxSize];
    int length;
}SeqList;

//05从有序顺序表中删除值重复的元素
bool remove(SeqList &s) {
    int n = s.length;
    if (!n) return false;
    int j = 0;
    for (int i = 0; i < n - 1; i++) {
        if (s.data[i] != s.data[i + 1]) {
            s.data[j++] = s.data[i];
        }
    }
    if (n >= 2 && s.data[n - 1] != s.data[n - 2]) s.data[j++] = s.data[n - 1];
    s.length = j;
    return true;
}

//06将两个有序顺序表合并成为一个新的有序顺序表，并返回新顺序表
bool mergeList(SeqList &s1, SeqList& s2, SeqList& s3) {
    int n1 = s1.length, n2 = s2.length;
    int pos = 0, i = 0, j = 0;
    while (i < n1 && j < n2) {
        if (s1.data[i] <= s2.data[j]) {
            if (pos == MaxSize) return false;
            s3.data[pos++] = s1.data[i++];
        } else {
            if (pos == MaxSize) return false;
            s3.data[pos++] = s2.data[j++];
        }
    }
    while (i != n1) {
        if (pos == MaxSize) return false;
        s3.data[pos++] = s1.data[i++];
    }
    while (j != n2) {
        if (pos == MaxSize) return false;
        s3.data[pos++] = s1.data[j++];
    }
    s3.length = pos;
    return true;
}

//07 已知在一维数组 A[m+n]中依次存放两个线性表(a:n)和(b:m)。
//编写一个函数,将数组中两个顺序表的位置互换,即将(b,,b,, b;,…,b,)放在(a, a, as,…,am)的前面。

bool exchange(DataTye A[], int n, int m, int arraySize) {
    reverse(A, 0, n + m - 1, arraySize);
    reverse(A, 0, m - 1, arraySize);
    reverse(A, m, n + m - 1, arraySize);
    return true;
}

void reverse(DataTye A[], int start, int end, int arraysize) {
    if (start >= end || end >= arraysize) return;
    for (int i = start, j = end; i <= j; i++, j--) {
        int tmp = A[i];
        A[i] = A[j];
        A[j] = A[i];
    }
}

//08 线性表A递增，要求设计一个算法以最短时间找到数值为x的元素，若找到，将其与后继交换位置，未找到就插入
//保证插入后有序
bool findElement(SeqList &s, DataTye x) {
    int arraySize = s.length;
    if (arraySize == 0) return false;
    int l = 0, r = arraySize - 1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (s.data[mid] == x) {
            if (mid == arraySize - 1) return false;
            int tmp = s.data[mid];
            s.data[mid] = s.data[mid + 1];
            s.data[mid + 1] = tmp;
            return true;
        } else if (s.data[mid] > x) {
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    if (arraySize == MaxSize) {
        return false;
    }
    for (int j = arraySize + 1; j > l; j--) {
        s.data[j] = s.data[j - 1];
    }
    s.data[l] = x;
    return true;
}

/*
给定三个序列 A、B、C，长度均为 n，且均为无重复元素的递增序列，请设计一个时间上尽可能高效的算法，
逐行输出同时存在于这三个序列中的所有元素。
例如，数组A为{1,2,3}，数组 B为{2,3,4}，数组C为{-1,0,2}，则输出 2。要求:
1)给出算法的基本设计思想。
2)根据设计思想，采用C或 C++语言描述算法，关键之处给出注释
3)说明你的算法的时间复杂度和空间复杂度。
*/

/*
1) 使用三指针的思路遍历三个序列，因其递增的特性可以采用如下算法：使用i,j,k分别遍历三个数组，每次循环开始判断
    A[i],B[j],C[k]是否有重复，全部重复就输出，没有全部重复就把这三个值最小的那个值对应的指针加一
2）代码如下
3）时间复杂度O(n)，空间复杂度O(1)
*/
bool repete(SeqList s1, SeqList s2, SeqList s3) {
    int n1 = s1.length, n2 = s2.length, n3 = s3.length;
    if (!n1 || !n2 || !n3) {
        return false;
    }
    for (int i = 0, j = 0, k = 0; i < n1 && j < n2 && k < n3;) {
        DataTye a = s1.data[i], b = s2.data[j], c = s3.data[k];
        DataTye mn = a;
        if (b < mn) mn = b;
        if (c < mn) mn = c;
        if (mn == a && mn == b && mn == c) {
            std::cout << a << '\n';
            i++, j++, k++;
        } else {
            if (mn == a) i++;
            else if (mn == b) j++;
            else k++;
        }
    }
}

//10 n个元素存在R中，设计一个时间和空间都高效的算法将R中元素循环左移p(0<p<n)个位置
bool shift(DataTye R[], int n, int p) {
    // 0 -> n - p
    // 1 -> n - p + 1 
    // i -> (n - p + i) % n
    if (!n) return false;
    for (int i = 0; i <= n / 2; i++) {
        int j = (n - p + i) % n;
        int t = R[i];
        R[i] = R[j];
        R[j] = t;
    }
    return true;
}

//11 定义两个序列的中位数是它们所有元素升序排列后的中位数，A和B是两个等长升序序列，设计一个时间和空间都优秀的算法
// 来找到它们的中位数
DataTye findMid(SeqList A, SeqList B) {
    int n = A.length;
    int cnt = 0, i = 0, j = 0, ans = -1;
    while (i < n && j < n) {
        if (cnt == n) return ans;
        if (A.data[i] < A.data[j]) {
            ans = A.data[i];
            i++;
        } else {
            ans = A.data[j];
            j++;
        }
        cnt++;
    }
    return ans;
}

//12 定义主元素是一个序列中出现次数严格大于一半的数，给定一个数组，设计一个尽可能高效的算法找出主元素
// 若找不到输出-1
void solve12(DataTye A[], int n) {
    int bitcount = 0, ans = 0, res = -1;
    for (int i = 31; i >= 0; i++) {
        for (int j = 0; j < n; j++) {
            if (A[j] >> i & 1) bitcount++;
        }
        if (bitcount > n / 2) {
            ans |= 1 << i;
            res = 0;
        }
        bitcount = 0;
    }
    if (res == -1) {
        std::cout << -1 << '\n';
        return;
    }
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (ans == A[i]) count++;
    }
    if (count <= n / 2) {
        std::cout << -1 << '\n';
        return;
    }
    std::cout << ans << '\n';
}

// 设计一个尽可能高效的算法找到一个含n个元素的数组中未出现的最小整数
/*
|a - b| + |b - c| + |c - a|
a b c: b - a + c - b + c - a = 2c - 2a
a c b: b - a + b - c + c - a = 2b - 2a
b a c: a - b + c - b + c - a = 2c - 2b
b c a: a - b + c - b + a - c = 2a - 2b
c a b: b - a + b - c + a - c = 2b - 2c
c b a:

*/

int main() {
    return 0;
}