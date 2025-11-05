#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

bool isNum(const string& t){
    if(t.empty()) return false;
    size_t j=0;
    if(t[0]=='+'||t[0]=='-'){ j++; if(j==t.size()) return false; }
    bool dot=false; int a=0,b=0;
    for(; j<t.size(); j++){
        char ch=t[j];
        if(ch=='.'){ if(dot) return false; dot=true; }
        else if(ch>='0'&&ch<='9'){ if(!dot) a++; else b++; }
        else return false;
    }
    if(!dot) return a>=1;
    return a>=1&&b>=1;
}

string addNums(const string& x, const string& y){
    auto split=[&](const string& s){
        bool neg=false; size_t i=0; if(s[0]=='+'||s[0]=='-'){ neg=(s[0]=='-'); i++; }
        size_t p=s.find('.',i);
        string A=(p==string::npos)? s.substr(i):s.substr(i,p-i);
        string B=(p==string::npos)? string():s.substr(p+1);
        size_t z=0; while(z<A.size()&&A[z]=='0') z++; A=(z==A.size()?"0":A.substr(z));
        return pair<bool,pair<string,string>>(neg,{A,B});
    };

    auto pack=[&](bool neg,string I,string F){
        while(!F.empty()&&F.back()=='0') F.pop_back();
        size_t z=0; while(z<I.size()&&I[z]=='0') z++; I=(z==I.size()?"0":I.substr(z));
        if(I=="0"&&F.empty()) return string("0");
        return (neg?string("-"):"")+I+(F.empty()?"":string(".")+F);
    };

    auto X=split(x), Y=split(y);
    bool sx=X.first, sy=Y.first;
    string xi=X.second.first, xf=X.second.second;
    string yi=Y.second.first, yf=Y.second.second;

    size_t f=max(xf.size(),yf.size()); xf.append(f-xf.size(),'0'); yf.append(f-yf.size(),'0');
    size_t m=max(xi.size(),yi.size()); xi.insert(0,m-xi.size(),'0'); yi.insert(0,m-yi.size(),'0');

    if(sx==sy){
        int c=0; string rf,ri;
        for(int k=(int)f-1;k>=0;k--){ int s=(xf[k]-'0')+(yf[k]-'0')+c; rf.push_back(char('0'+(s%10))); c=s/10; }
        reverse(rf.begin(),rf.end());
        for(int k=(int)m-1;k>=0;k--){ int s=(xi[k]-'0')+(yi[k]-'0')+c; ri.push_back(char('0'+(s%10))); c=s/10; }
        if(c) ri.push_back(char('0'+c)); reverse(ri.begin(),ri.end());
        return pack(sx,ri,rf);
    }else{
        bool yGreater = make_pair(xi,xf) < make_pair(yi,yf);
        if(yGreater){ swap(sx,sy); swap(xi,yi); swap(xf,yf); }
        int brr=0; string rf(f,'0'),ri(m,'0');
        for(int k=(int)f-1;k>=0;k--){ int u=(xf[k]-'0')-brr, v=(yf[k]-'0'); if(u<v){ u+=10; brr=1; } else brr=0; rf[k]=char('0'+(u-v)); }
        for(int k=(int)m-1;k>=0;k--){ int u=(xi[k]-'0')-brr, v=(yi[k]-'0'); if(u<v){ u+=10; brr=1; } else brr=0; ri[k]=char('0'+(u-v)); }
        return pack(sx,ri,rf);
    }
}

int main(){
    string fpath;
    cout<<"What’s the name of the input file: ";
    cin>>fpath;

    ifstream in(fpath);
    if(!in){
        cout<<"Could not open the file.\n";
        return 0;
    }

    string left,right;
    int row=0;
    while(in>>left>>right){
        row++;
        bool goodL=isNum(left), goodR=isNum(right);
        if(!goodL||!goodR){
            if(!goodL) cout<<"Line "<<row<<": "<<left<<" isn’t a valid number.\n";
            if(!goodR) cout<<"Line "<<row<<": "<<right<<" isn’t a valid number.\n";
            continue;
        }
        cout<<"Line "<<row<<": "<<left<<" + "<<right<<" = "<<addNums(left,right)<<"\n";
    }

    cout<<"Finished checking the file.\n";
    return 0;
}

