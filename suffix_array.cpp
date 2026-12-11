// Suffix Array - prefix doubling, O(n log^2 n)
// Merge sort on tags (r1, r2) + linear scan to assign new ranks.
// Prints the inverse suffix array at every iteration, then the final suffix array.

#include <iostream>
#include <string>
using namespace std;

struct Tag
{
   int id;  // suffix id (start index)
   int r1;  // rank of first half (first 2^k chars)
   int r2;  // rank of second half (the 2^k chars after that), -1 if out of range
};


bool lessTag(const Tag& a, const Tag& b)
{
    if (a.r1 != b.r1)
    {
        return a.r1 < b.r1;
    }
      
      return a.r2 < b.r2;
}

void mergeSort(Tag* a, Tag* tmp, int l, int r)
{
    if (r - l <= 1)
    {
        return;
    }

    int m = (l + r) / 2;

    mergeSort(a, tmp, l, m);
    mergeSort(a, tmp, m, r);

    int i = l;
    int j = m;
    int k = l;

    // Merge the two sorted halves
    while (true)
    {
        if (i >= m || j >= r)
        {
            break;
        }

        if (lessTag(a[i], a[j]))
        {
            tmp[k] = a[i];
            i++;
        }
        else
        {
            tmp[k] = a[j];
            j++;
        }

        k++;
    }

    // Copy remaining elements from the left half
    while (i < m)
    {
        tmp[k] = a[i];
        i++;
        k++;
    }

    // Copy remaining elements from the right half
    while (j < r)
    {
        tmp[k] = a[j];
        j++;
        k++;
    }

    // Copy the merged result back into the original array
    for (k = l; k < r; k++)
    {
        a[k] = tmp[k];
    }
}


// ---------- [Member 3] Linear scan: sorted tags -> new rank per suffix id ----------
// Equal tags get equal rank; rank increases by 1 whenever the tag changes (dense ranks).
// Returns the max rank assigned.
int assignRanks(Tag* sorted, int n, int* rank)
{
   int i;
   int cur=0;
   rank[sorted[0].id]=0;
   for(i=1; i<n; i++)
   {
      if(lessTag(sorted[i-1], sorted[i])) cur++;  // tags differ
      rank[sorted[i].id]=cur;
   }
   return cur;
}

// ---------- [Member 1] Printing ----------
void printArray(int* v, int n)
{
   int i;
   for(i=0; i<n; i++) cout<<v[i]<<" ";
   cout<<endl;
}

// ---------- Main algorithm ----------
// Returns a new[] array holding the suffix array (caller must delete[] it)
int* buildSuffixArray(string s)
{
   if(s.empty() || s[s.size()-1]!='$') s+='$';  // sentinel; '$' < letters in ASCII
   int n=s.size();
   int i, k, len, maxRank;

   Tag* tags=new Tag[n];
   Tag* tmp=new Tag[n];
   int* rank=new int[n];
   int* sa=new int[n];

   // Iteration 0: rank by first character only (prefix length 2^0 = 1)
   for(i=0; i<n; i++)
   {
      tags[i].id=i;
      tags[i].r1=(unsigned char)s[i];
      tags[i].r2=0;
   }
   mergeSort(tags, tmp, 0, n);
   maxRank=assignRanks(tags, n, rank);
   cout<<"Iter 0 (len 1): ";
   printArray(rank, n);

   // Iterations 1, 2, ...: prefix length doubles each time
   for(k=0; maxRank<n-1; k++)
   {
      len=1<<k;  // shift used to look at the second half

      // set tags: r1 = rank[i], r2 = rank[i + len] (or -1 if past the end)
      for(i=0; i<n; i++)
      {
         tags[i].id=i;
         tags[i].r1=rank[i];
         if(i+len<n) tags[i].r2=rank[i+len];
         else tags[i].r2=-1;
      }

      mergeSort(tags, tmp, 0, n);
      maxRank=assignRanks(tags, n, rank);

      cout<<"Iter "<<k+1<<" (len "<<len*2<<"): ";
      printArray(rank, n);
   }

   // rank is the INVERSE suffix array; build the suffix array in O(n)
   for(i=0; i<n; i++) sa[rank[i]]=i;

   delete[] tags;
   delete[] tmp;
   delete[] rank;
   return sa;
}

int main()
{
   string s;
   cin>>s;  // e.g. ACGACTACGATAAC$

   int n=s.size();
   if(s[n-1]!='$') n++;  // length after the sentinel is appended

   int* sa=buildSuffixArray(s);
   cout<<"Suffix array: ";
   printArray(sa, n);

   delete[] sa;
   return 0;
}
