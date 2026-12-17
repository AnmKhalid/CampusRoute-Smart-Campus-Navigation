#pragma once
#include <vector>
#include <functional>

namespace campusroute::dsa {

template<typename T,typename Compare=std::less<T>>
void insertionSort(std::vector<T>& a,Compare comp=Compare{}) {
    for(std::size_t i=1;i<a.size();++i){T key=a[i];std::size_t j=i;while(j>0&&comp(key,a[j-1])){a[j]=a[j-1];--j;}a[j]=key;}
}

template<typename T,typename Compare=std::less<T>>
void bubbleSort(std::vector<T>& a,Compare comp=Compare{}) {
    if(a.size()<2)return;
    for(std::size_t end=a.size();end>1;--end){bool swapped=false;for(std::size_t j=1;j<end;++j)if(comp(a[j],a[j-1])){std::swap(a[j],a[j-1]);swapped=true;}if(!swapped)break;}
}

template<typename T,typename Compare=std::less<T>>
void mergeSort(std::vector<T>& a,Compare comp=Compare{}) {
    if(a.size()<2)return;
    std::vector<T> temp(a.size());
    auto rec=[&](auto&& self,std::size_t left,std::size_t right)->void{
        if(right-left<=1) return;
        std::size_t mid=left+(right-left)/2;
        self(self,left,mid);
        self(self,mid,right);
        std::size_t i=left,j=mid,k=left;
        while(i<mid&&j<right){if(comp(a[j],a[i]))temp[k++]=a[j++];else temp[k++]=a[i++];}
        while(i<mid) temp[k++]=a[i++];
        while(j<right) temp[k++]=a[j++];
        for(std::size_t p=left;p<right;++p)a[p]=temp[p];
    };
    rec(rec,0,a.size());
}

} // namespace campusroute::dsa
