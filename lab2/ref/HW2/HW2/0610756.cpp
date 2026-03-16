#include<iostream>
#include<fstream>
#include<cmath>
#include<vector> 
using namespace std;
struct vertex
{
	vector<int> connect_net;
};
struct net
{
	vector<int> connect_vertex;
};
int main()
{
	char input[]= "input2.txt.hgr";
	int min,max;
	int vertex_size;
	int net_size;
	int num=0;
	char a;
	vertex* vertexlist;
	net* netlist;
	//對資料初始設定 
	vertexlist=new vertex[vertex_size];
	netlist=new net[net_size];
	ifstream infile;
	infile.open(input, ios::in);
	infile>>net_size;
	infile>>vertex_size;
	if(vertex_size<20)
	{
		if(vertex_size%2==0)
		{
		min=vertex_size/2;
		max=vertex_size/2;			
		}
		else
		{
		min=vertex_size/2;			
		max=vertex_size/2+1;			
		}
	}
	else
	{
		min=ceil(0.45*vertex_size);
		max=floor(0.55*vertex_size);
	}
	infile.get(a);//eat enter
	infile.get(a);
	for(int i=0;i<net_size-1;i++)
	{
		while(1)
		{
			if(a==' ')
			{
				netlist[i].connect_vertex.push_back(num);
				infile.get(a);
				num=0;
				if(a=='\n')
				{
					infile.get(a);					
					break;
				}
			}
			else if(a=='\n') 
			{
				infile.get(a);
				break;
			} 
			else
			{
				num=num*10+(a-'0');
				infile.get(a);
			}
		}
	}
	
	while(1)
	{
		if(a==' ')
		{
			netlist[net_size-1].connect_vertex.push_back(num);
			num=0;
			if(!infile.get(a))
			{
				break;
			}
		}
		else if(a=='\n') 
		{
			num=0;
			break;
		} 
		else
		{
			num=num*10+(a-'0');
			//cout<<a<<' ';
			if(!infile.get(a))
			{
				netlist[net_size-1].connect_vertex.push_back(num);
				break;
			}
		}
	}
	infile.close();
	int size;
	for(int i=0;i<net_size;i++)
	{
//		size=netlist[i].connect_vertex.size();
		cout<<"a";
//		for(int j=0;j<net_size;j++)
//		{
//			vertexlist[j].connect_net.push_back(i);
//			cout<<":";
//		}
	 } 
//	cout<< netlist[0].connect_vertex.size()<<endl;
//	cout<< netlist[1].connect_vertex.size()<<endl;
//	cout<<netlist[net_size-1].connect_vertex.size()<<endl;
	system("pause");
	return 0;
}
