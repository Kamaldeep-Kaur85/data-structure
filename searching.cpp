#include<iostream>
using namespace std;
//linear search
int lin_search(int a[],int n,int item){
    int i;
    for (i=0;i<n;i++){
        if(a[i]==item){
            cout<<"item:"<<item<<" found at pos:"<<i+1;
            return i+1;
        }
    }
    if(i==n){
        cout<<"item not found!";
        return 0;
    }
}
int bin_search(int a[],int n,int item){
    int ep,sp,mid;
    sp=0;
    ep=n-1;
    while(sp<=ep){
        mid=(ep+sp)/2;
        if(a[mid]==item){
            cout<<"item :"<<item<<" found at pos:"<<mid+1;
            return mid+1;
        }
        else if(a[mid]<item){
            sp=mid+1;
        }
        else {
            ep=mid-1;
        }
    }
    cout<<"item not found";
    return 0;
}


int main(){
int arr[100],n,item,pos;
cout<<"enter size of array:";
cin>>n;
cout<<"enter elements in array:";
for(int i=0;i<n;i++){
    cin>>arr[i];
}

cout<<"array after sorting:";
for(int i=0;i<n;i++){
    cout<<arr[i]<<" ";
}
cout<<"enter item to find:";
cin>>item;
cout<<"\nitem found by linear search:"<<lin_search(arr,n,item)<<endl;
cout<<"\nitem found by binary search:"<<bin_search(arr,n,item);
}