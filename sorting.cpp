#include<iostream>
using namespace std;
//bubble sort
void bubble_sort(int a[],int n){
    int i,j;
    for(i=0;i<n;i++){
        {
            for(j=i+1;j<n;j++){
                if(a[i]>a[j]){
                    int t=a[i];
                    a[i]=a[j];
                    a[j]=t;
                }
            }
        }
    }
}
//selection sort
void selection_sort(int a[],int n){
    int i,j,min;
    for(i=0;i<n;i++){
        min=i;
        for(j=i+1;j<n;j++){
            if(a[min]>a[j])
            {
                min=j;
            }
        }
        if(min!=i){
            int t=a[min];
            a[min]=a[i];
            a[i]=t;
        }
    }
}
//insertion sort
void insertion_sort(int arr[],int n){
    for(int i=1;i<n;i++){
        int ele=arr[i];
        int j;
        for(j=i-1;j>=0;j--){
            if(ele<arr[j]){
                arr[j+1]=arr[j];
            }
        }
         arr[j+1]=ele;
    }
}
int* partition(int arr[],int a ,int b){
    int ar[b];
    for(int i=a;i<=b;i++){
        ar[i]=arr[i];
    }
    return ar;
}
void swap(int &a,int&b){
    int t=a;
    a=b;
    b=t;
}
void quick_sort(int arr[],int n)
{
    int p=0;
    int i=1;
    int j=n-1;
    while(i<n){
        if(arr[i]>arr[p]){
            break;
        }
    i++;
    }
    while(j>=0){
        if(arr[j]<arr[p]){
            break;
        }
        j--;
    }
    if(j<=i){
      swap(arr[j],arr[p]);
      quick_sort(partition(arr,p,j),j+1);
    }
    else{
        swap(arr[i],arr[j]);
    }
}
int main(){
int arr[100],n,item,pos;
cout<<"enter size of array:";
cin>>n;
cout<<"enter elements in array:";
for(int i=0;i<n;i++){
    cin>>arr[i];
}
quick_sort(arr,n);
cout<<"array after bubble sortsorting:";
for(int i=0;i<n;i++){
    cout<<arr[i]<<" ";
}
/*insertion_sort(arr,n);
cout<<"array after insertion sorting:";
for(int i=0;i<n;i++){
    cout<<arr[i]<<" ";
}
selection_sort(arr,n);
cout<<"array after selection sorting:";
for(int i=0;i<n;i++){
    cout<<arr[i]<<" ";


}*/
return 0;}