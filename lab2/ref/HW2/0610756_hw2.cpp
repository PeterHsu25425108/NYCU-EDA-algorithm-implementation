#include<iostream>
#include<fstream>
#include<cmath>
#include<vector> 
using namespace std;
struct vertex
{
	vector<int> connect_net;
	int locked ;
	int part;
	int gain;
	vertex()
	{
		locked = -1;
		part = 1;
		gain = 0;
	}
};
struct net
{
	vector<int> connect_vertex;
	int A;
	int B;
};
struct bucket
{
	int cell_num;
	bucket* next_ptr;
};
struct step
{
	int move;
	int self_gain;
	int sum_gain;
	int A;
};
int A(net* netlist,vertex* vertexlist,int i);
int B(net* netlist, vertex* vertexlist, int i);
void compute_gain(net* netlist, vertex* vertexlist, int vertex_size,int net_size);
void update_gain(net* netlist, vertex* vertexlist, bucket* bucketlist, int vertex,int Pmax);
void push(bucket* bucketlist, int gain, int vertex);
void remove(bucket* bucketlist, int gain, int vertex,int Pmax);
void insert(bucket* bucketlist, int gain, int vertex,int Pmax);
int find_and_check(bucket* bucketlist, vertex* vertexlist, int A, int min, int max, int size_bucket);
int find_and_check2(bucket* bucketlist, vertex* vertexlist, int min, int max, int size_bucket);
void Delete(bucket* bucketlist,int size);
/////A區塊:1 B區塊:0
int main(int argc, char* argv[])
{
	int min, max;
	int vertex_size;
	int net_size;
	int num = 0;
	int sum_gain,small_gain;
	int Pmax = 0;
	int A = 0;
	int move_vertex;
	int count = 0;
	int offset;
	int max_gain = -Pmax;
	int final_steps;
	float delta_A = Pmax;
	bool flag = false;
	bucket* bucketlist;
	char a;
	vertex* vertexlist;
	net* netlist;
	step* steplist;
	//對資料初始設定 
	ifstream infile;
	ofstream outfile;
	infile.open(argv[1], ios::in);
	infile >> net_size;
	infile >> vertex_size;
	vertexlist = new vertex[vertex_size];
	netlist = new net[net_size];
	steplist = new step[vertex_size];
	vector <int> first_move;
	if (vertex_size > 10000)
		offset = 9;
	else
		offset = 99;
	if (vertex_size < 20)
	{
		if (vertex_size % 2 == 0)
		{
			flag = true;
			min = vertex_size / 2 - 1;
			max = vertex_size / 2 + 1;
		}
		else
		{
			min = vertex_size / 2;
			max = vertex_size / 2 + 1;
		}
	}
	else
	{
		min = ceil(0.45*vertex_size);
		max = floor(0.55*vertex_size);
	}
	infile.get(a);//eat enter
	infile.get(a);
	for (int i = 0; i < net_size - 1; i++)
	{
		while (1)
		{
			if (a == ' ')
			{
				netlist[i].connect_vertex.push_back(num - 1);
				infile.get(a);
				num = 0;
				if (a == '\n')
				{
					infile.get(a);
					break;
				}
			}
			else if (a == '\n')
			{
				netlist[i].connect_vertex.push_back(num - 1);
				num = 0;
				infile.get(a);
				break;
			}
			else
			{
				num = num * 10 + (a - '0');
				infile.get(a);
			}
		}
	}
	while (1)
	{
		if (a == ' ')
		{
			netlist[net_size - 1].connect_vertex.push_back(num - 1);
			num = 0;
			if (!infile.get(a))
			{
				break;
			}
			else if (a == '\n')
			{
				break;
			}
		}
		else if (a == '\n')
		{
			netlist[net_size - 1].connect_vertex.push_back(num - 1);
			num = 0;
			break;
		}
		else
		{
			num = num * 10 + (a - '0');
			//cout<<a<<' ';
			if (!infile.get(a))
			{
				netlist[net_size - 1].connect_vertex.push_back(num - 1);
				break;
			}
		}
	}
	infile.close();
	A = vertex_size;
	for (int i = 0; i < net_size; i++)
	{
		for (int j = 0; j < netlist[i].connect_vertex.size(); j++)
		{
			vertexlist[netlist[i].connect_vertex[j]].connect_net.push_back(i);
			Pmax++;
		}
	}
	compute_gain(netlist, vertexlist, vertex_size,net_size);
	bucketlist = new bucket[Pmax * 2 + 1];
	for (int i = 0; i < Pmax * 2 + 1; i++)
	{
		bucketlist[i].cell_num = -1;
		bucketlist[i].next_ptr = NULL;
	}
	for (int i = 0; i < vertex_size; i++)
	{
		push(bucketlist, Pmax + vertexlist[i].gain, i);
	}
	while (A >ceil(vertex_size / 2))
	{
		move_vertex = find_and_check2(bucketlist, vertexlist, min, max, Pmax * 2 + 1);
		update_gain(netlist, vertexlist, bucketlist, move_vertex, Pmax);
		A--;
		first_move.push_back(move_vertex);
	}
	for (int i = 0; i < first_move.size(); i++)
	{
		vertexlist[first_move[i]].part = 0;
	}
	while (1)
	{
		A = 0;
		for (int i = 0; i < vertex_size; i++)
		{
			if (vertexlist[i].part == 1)
				A++;
		}
		Delete(bucketlist, 2 * Pmax + 1);
		compute_gain(netlist, vertexlist, vertex_size,net_size);
		for (int i = 0; i < vertex_size; i++)
		{
			push(bucketlist, Pmax + vertexlist[i].gain, i);
		}
		sum_gain = 0;
		count = 0;
		small_gain = 0;
		while (count < vertex_size)
		{
			move_vertex = find_and_check(bucketlist, vertexlist, A, min, max, Pmax * 2 + 1);
			steplist[count].move = move_vertex;
			steplist[count].self_gain = vertexlist[move_vertex].gain;
			sum_gain = sum_gain + vertexlist[move_vertex].gain;
			steplist[count].sum_gain = sum_gain;
			if (vertexlist[move_vertex].part == 1)
				A--;
			else
				A++;
			steplist[count].A = A;
			update_gain(netlist, vertexlist, bucketlist, move_vertex, Pmax);
			int net;
			count++;
			if (vertexlist[move_vertex].gain > 0)
			{
				small_gain = 0;
			}
			else
			{
				small_gain++;
				if (small_gain > offset)
				{
					break;
				}
			}
		}
		max_gain = -Pmax;
		delta_A = Pmax;
		vector <int> max_gain_steps;
		if (flag == false)
		{
			for (int i = 0; i <count; i++)
			{
				if (steplist[i].sum_gain > max_gain)
				{
					max_gain = steplist[i].sum_gain;
					final_steps = i;
				}

			}
			if (max_gain <= 0)
			{
				//cout << "Gmax1: " << max_gain << " Final Steps: " << final_steps << " Count: " << count << endl;
				outfile.open(argv[2], ios::out);
				for (int i = 0; i < vertex_size; i++)
				{
					outfile << vertexlist[i].part << endl;
				}
				outfile.close();
				return 0;
			}
			for (int i = 0; i < count; i++)
			{
				if (steplist[i].sum_gain == max_gain)
				{
					max_gain_steps.push_back(i);
				}
			}
			for (int i = 0; i < max_gain_steps.size(); i++)
			{
				if (abs(steplist[max_gain_steps[i]].A - float(vertex_size / (2.0))) < delta_A)
				{
					delta_A = abs(steplist[max_gain_steps[i]].A - float(vertex_size / (2.0)));
					final_steps = max_gain_steps[i];
				}
			}
			//cout << "Gmax2: " << max_gain << "Final Steps: " << final_steps << endl;
			for (int i = 0; i <= final_steps; i++)
			{
				vertexlist[steplist[i].move].part = 1 - vertexlist[steplist[i].move].part;
			}
		}

		else//偶數點
		{
			bool stop1 = false;
			int temp_max;
			for (int i = 0; i < count; i++)
			{
				if (steplist[i].sum_gain > max_gain)
				{
					max_gain = steplist[i].sum_gain;
					final_steps = i;
				}
			}
			temp_max = max_gain;
			if (max_gain <= 0)
			{
				//cout << "Gmax1: " << max_gain << " Final Steps: " << final_steps << endl;
				outfile.open(argv[2], ios::out);
				for (int i = 0; i < vertex_size; i++)
				{
					outfile << vertexlist[i].part << endl;
				}
				outfile.close();
				return 0;
			}
			while (1)
			{
				for (int i = 0; i < count; i++)
				{
					if (steplist[i].sum_gain == max_gain)
					{
						max_gain_steps.push_back(i);
					}
				}
				for (int i = 0; i < max_gain_steps.size(); i++)
				{
					if (steplist[max_gain_steps[i]].A == vertex_size / 2)
					{
						final_steps = max_gain_steps[i];
						//cout << "Gmax2: " << max_gain << "Final Steps: " << final_steps << endl;
						for (int i = 0; i <= final_steps; i++)
						{
							vertexlist[steplist[i].move].part = 1 - vertexlist[steplist[i].move].part;
							cout << steplist[i].move << endl;
						}
						stop1 = true;
						break;
					}
				}
				if (stop1)
				{
					break;
				}
				//cout << "not break" << endl;
				vector < int >::iterator iter = max_gain_steps.begin();
				for (; iter != max_gain_steps.end();)
				{
					iter = max_gain_steps.erase(iter);
				}
				max_gain = -Pmax;
				for (int i = 0; i < count; i++)
				{
					if (steplist[i].sum_gain<temp_max&&steplist[i].sum_gain > max_gain)
					{
						max_gain = steplist[i].sum_gain;
					}
				}
				if (max_gain <= 0)
				{
					cout << "Gmax1: " << max_gain << " Final Steps: " << final_steps << endl;
					outfile.open(argv[2], ios::out);
					for (int i = 0; i < vertex_size; i++)
					{
						outfile << vertexlist[i].part << endl;
					}
					outfile.close();
					return 0;
				}
				for (int i = 0; i < count; i++)
				{
					if (steplist[i].sum_gain == max_gain)
					{
						max_gain_steps.push_back(i);
					}
				}
			}
		}
	}

	outfile.open(argv[2], ios::out);
	for (int i = 0; i < vertex_size; i++)
	{
		outfile << vertexlist[i].part << endl;
	}
	outfile.close();
	return 0;
}
int A(net* netlist, vertex* vertexlist, int i)
{
	int num = 0;
	for (int j = 0; j < netlist[i].connect_vertex.size(); j++)
	{
		if (vertexlist[netlist[i].connect_vertex[j]].part == 1)
			num++;
	}
	return num;
}
int B(net* netlist, vertex* vertexlist, int i)
{
	int num = 0;
	for (int j = 0; j < netlist[i].connect_vertex.size(); j++)
	{
		if (vertexlist[netlist[i].connect_vertex[j]].part == 0)
			num++;
	}
	return num;
}
int F(net* netlist, vertex* vertexlist, int net,int part)
{
	if (part == 1)
		return A(netlist,vertexlist,net);
	else
		return B(netlist, vertexlist, net);
}
int T(net* netlist, vertex* vertexlist, int net, int part)
{
	if (part == 1)
		return B(netlist, vertexlist, net);
	else
		return A(netlist, vertexlist, net);
}
void compute_gain(net* netlist, vertex* vertexlist,int vertex_size,int net_size)
{
	//cout << "compute_gain_count_FT" << endl;
	int net;
	for (int i = 0; i < net_size; i++)
	{
		netlist[i].A = A(netlist, vertexlist, i);
		netlist[i].B = B(netlist, vertexlist, i);
	}
	for (int i = 0; i < vertex_size; i++)
	{
		vertexlist[i].gain = 0;
		vertexlist[i].locked = -1;
		if (vertexlist[i].part == 1)
		{
			for (int j = 0; j < vertexlist[i].connect_net.size(); j++)
			{
				net = vertexlist[i].connect_net[j];
				if (netlist[net].A == 1)
					vertexlist[i].gain++;
				if (netlist[net].B == 0)
					vertexlist[i].gain--;
			}
		}
		else
		{
			for (int j = 0; j < vertexlist[i].connect_net.size(); j++)
			{
				net = vertexlist[i].connect_net[j];
				if (netlist[net].B == 1)
					vertexlist[i].gain++;
				if (netlist[net].A == 0)
					vertexlist[i].gain--;
			}
		}
	}
	//cout << "finish_compute_gain_count_FT" << endl;
	return;
}
void update_gain(net* netlist, vertex* vertexlist, bucket* bucketlist, int vertex,int Pmax)
{
	vertexlist[vertex].locked = 1;
	int net,ver;
	remove(bucketlist, vertexlist[vertex].gain + Pmax, vertex, Pmax);
	if (vertexlist[vertex].part == 1)
	{
		for (int i = 0; i < vertexlist[vertex].connect_net.size(); i++)
		{
			net = vertexlist[vertex].connect_net[i];
			//cout << "net" << net;
			if (netlist[net].B == 0)
			{
				for (int j = 0; j < netlist[net].connect_vertex.size(); j++)
				{
					ver = netlist[net].connect_vertex[j];
					if (vertexlist[ver].locked == -1)
					{
						remove(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
						vertexlist[ver].gain = vertexlist[ver].gain + 1;
						insert(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
					}
				}
			}
			else if (netlist[net].B == 1)
			{
				for (int j = 0; j < netlist[net].connect_vertex.size(); j++)
				{
					ver = netlist[net].connect_vertex[j];
					if (vertexlist[ver].locked == -1)
					{
						if (vertexlist[ver].part == 0)
						{
							remove(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
							vertexlist[ver].gain = vertexlist[ver].gain - 1;
							insert(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
						}
					}
				}
			}
			netlist[net].A--;
			netlist[net].B++;
			if (netlist[net].A == 0)
			{
				for (int j = 0; j < netlist[net].connect_vertex.size(); j++)
				{
					ver = netlist[net].connect_vertex[j];
					if (vertexlist[ver].locked == -1)
					{
						remove(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
						vertexlist[ver].gain = vertexlist[ver].gain - 1;
						insert(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
					}
				}
			}
			else if (netlist[net].A == 1)
			{
				for (int j = 0; j < netlist[net].connect_vertex.size(); j++)
				{
					ver = netlist[net].connect_vertex[j];
					if (vertexlist[ver].locked == -1)
					{
						if (vertexlist[ver].part == 1)
						{
							remove(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
							vertexlist[ver].gain = vertexlist[ver].gain + 1;
							insert(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
						}
					}
				}
			}
		}
	}
	else//part==0
	{
		for (int i = 0; i < vertexlist[vertex].connect_net.size(); i++)
		{
			net = vertexlist[vertex].connect_net[i];
			if (netlist[net].A == 0)
			{
				for (int j = 0; j < netlist[net].connect_vertex.size(); j++)
				{
					ver = netlist[net].connect_vertex[j];
					if (vertexlist[ver].locked == -1)
					{
						remove(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
						vertexlist[ver].gain = vertexlist[ver].gain + 1;
						insert(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
					}
				}
			}
			else if (netlist[net].A == 1)
			{
				for (int j = 0; j < netlist[net].connect_vertex.size(); j++)
				{
					ver = netlist[net].connect_vertex[j];
					if (vertexlist[ver].locked == -1)
					{
						if (vertexlist[ver].part == 1)
						{
							remove(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
							vertexlist[ver].gain = vertexlist[ver].gain - 1;
							insert(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
						}
					}
				}
			}
			netlist[net].B--;
			netlist[net].A++;
			if (netlist[net].B == 0)
			{
				for (int j = 0; j < netlist[net].connect_vertex.size(); j++)
				{
					ver = netlist[net].connect_vertex[j];
					if (vertexlist[ver].locked == -1)
					{
						remove(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
						vertexlist[ver].gain = vertexlist[ver].gain - 1;
						insert(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
					}
				}
			}
			else if (netlist[net].B == 1)
			{
				for (int j = 0; j < netlist[net].connect_vertex.size(); j++)
				{
					ver = netlist[net].connect_vertex[j];
					if (vertexlist[ver].locked == -1)
					{
						if (vertexlist[ver].part == 0)
						{
							remove(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
							vertexlist[ver].gain = vertexlist[ver].gain + 1;
							insert(bucketlist, vertexlist[ver].gain + Pmax, ver, Pmax);
						}
					}
				}
			}
		}
	}
	return;
}
void  push(bucket* bucketlist, int gain_pmax, int vertex)
{

	if (bucketlist[gain_pmax].cell_num == -1)
	{
		bucketlist[gain_pmax].cell_num = vertex;
	}
	else
	{
		bucket* ptr;
		bucket* now;
		now = new bucket;
		now->cell_num = vertex;
		now->next_ptr = NULL;
		ptr = &bucketlist[gain_pmax];
		while (ptr->next_ptr != NULL)
		{
			ptr = ptr->next_ptr;
		}
		ptr->next_ptr = now;
	}
	return;
}
void insert(bucket* bucketlist, int gain_pmax, int vertex, int Pmax)
{
	if (bucketlist[gain_pmax].cell_num == -1)
	{
		bucketlist[gain_pmax].cell_num = vertex;
		return;
	}
	else
	{
		bucket* ptr;
		ptr = &bucketlist[gain_pmax];
		bucket* now;
		now = new bucket;
		if (vertex < ptr->cell_num)//家在開頭
		{
			now->cell_num = ptr->cell_num;
			now->next_ptr = ptr->next_ptr;
			ptr->cell_num = vertex;
			ptr->next_ptr = now;
			return;
		}
		now->cell_num = vertex;
		now->next_ptr = NULL;
		bool flag = false;
		while (ptr->next_ptr != NULL)
		{
			if ((ptr->next_ptr)->cell_num > vertex)
			{
				now->next_ptr = ptr->next_ptr;
				ptr->next_ptr = now;
				flag = true;
				return;
			}
			ptr = ptr->next_ptr;
		}
		ptr->next_ptr = now;
	}
	return;
}
void remove(bucket* bucketlist, int gain_pmax, int vertex,int Pmax)
{
	if (bucketlist[gain_pmax].next_ptr == NULL)
	{
		if (bucketlist[gain_pmax].cell_num == vertex)
		{
			bucketlist[gain_pmax].cell_num = -1;
			return;
		}

	}
	else
	{
		bucket* now;
		bucket*temp;
		now = &bucketlist[gain_pmax];
		if (now->cell_num == vertex)
		{
			now->cell_num = now->next_ptr->cell_num;
			now->next_ptr = now->next_ptr->next_ptr;
			return;
		}
		else
		{
			while (now->next_ptr != NULL)
			{
				if (now->next_ptr->cell_num == vertex)
				{
					temp = now->next_ptr;
					now->next_ptr = now->next_ptr->next_ptr;
					return;
				}
				now = now->next_ptr;
			}
		}

	}
	return;

	
}
int find_and_check(bucket* bucketlist, vertex* vertexlist, int A, int min, int max,int size_bucket)
{
	int cell_num=-1;
	int new_A;
	bucket* now;
	bool flag = false;
	for (int i = size_bucket - 1; i >= 0; i--)
	{
		if (bucketlist[i].cell_num != -1)
		{
			cell_num = bucketlist[i].cell_num;
			if (vertexlist[cell_num].part == 1)
				new_A = A - 1;
			else
				new_A = A + 1;
			if (new_A >= min && new_A <= max)
			{
				break;
			}
			else
			{
				now = bucketlist[i].next_ptr;
				while (now != NULL)
				{
					cell_num = now->cell_num;
					if (vertexlist[cell_num].part == 1)
						new_A = A - 1;
					else
						new_A = A + 1;
					if (new_A >= min && new_A <= max)
					{
						flag = true;
						break;
					}	
					now = now->next_ptr;
				}
				if (flag)
					break;
			}
		}
	}
	return cell_num;
}
int find_and_check2(bucket* bucketlist, vertex* vertexlist, int min, int max, int size_bucket)
{
	bool flag = false;
	for (int i = size_bucket - 1; i >= 0; i--)
	{
		if (bucketlist[i].cell_num != -1)
		{
			return bucketlist[i].cell_num;
		}
	}
}
void Delete(bucket* bucketlist, int size)
{
	bucket* now,*next;
	for (int i = 0; i < size; i++)
	{
		if (bucketlist[i].cell_num!=-1)
		{
			bucketlist[i].cell_num = -1;
			now = bucketlist[i].next_ptr;
			while (now != NULL)
			{
				next = now->next_ptr;
				delete now;
				now = next;
			}
			bucketlist[i].next_ptr = NULL;
		}
	}
}


