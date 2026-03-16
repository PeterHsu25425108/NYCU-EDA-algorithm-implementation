#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <cstring>
using namespace std;
class line
{
public:
	int start;
	int end;
	int num;
	vector <int>upspring;
	vector <int>downspring;
	int up;
	int track;
	line(int a, int b, int c)
	{
		start = a;
		end = b;
		num = c;
		up = 0;
		track = -1;
	}
};
//用於定義set是否要插入的比較方式 
struct fun_line
{
	bool operator()(const line & first, const line & second)
	{
		return first.num != second.num;
	}
};
struct pin
{
	vector <int> line_set;
};
int main(int argc, char** argv)
{
	ifstream file;
	ofstream outfile;
	size_t length = strlen(argv[1])-3;
	char* file2;
	file2 = new char[length];
	for (int i = 0; i < length; i++)
	{
		file2[i] = argv[1][i];
	}
	string filename(file2);
	filename = filename + ".out";
	const char *s = filename.data();
	//strcpy(s,filename.c_str());
	file.open(argv[1], ios::in);
	outfile.open(s, ios::out);
	string data; 
	vector <int>up_col;
	vector <int> down_col;
	int num;
	int count;
	int max=-1;
	getline(file, data);
	stringstream vertex1(data);
	while (vertex1 >> num)
	{
		up_col.push_back(num);
		if (num > max)
			max = num;
	}
	getline(file, data);
	stringstream vertex2(data);
	while (vertex2 >> num)
	{
		down_col.push_back(num);
		if (num > max)
			max = num;
	}
	pin *pin_set;
	pin_set = new pin[max+1];
	/////////////測試讀檔//////////
	//cout << up_col.size() << " " << down_col.size() << endl;
	//	for(int j=0;j< up_col.size();j++)
	//	{
	//		cout<<up_col[j]<<" ";
	//	}
	//	cout<<endl;
	//	for(int j=0;j< down_col.size();j++)
	//	{
	//		cout<<down_col[j]<<" ";
	//	}
	//	cout<<endl;
		
		////////////////////////////
	vector <line> abc;//用來存所有的線 
	int key;//用來暫存某條線的編號 
	int line_start, line_end;//用來暫存某條線的起點和終點 
	count = 0;
	for (int i = 0; i < up_col.size(); i++)
	{
		if (up_col[i] > 0)//代表這個位置有線的起點 (在上列) 
		{
			line_start = i;
			line_end = 0;
			key = up_col[i];
			if (down_col[i] == key)//意外狀況:開始跟結束在同一個column 
			{
				line_end = i;
				pin_set[key].line_set.push_back(count);
				abc.push_back(line(line_start, line_end, key));
				abc[abc.size() - 1].track = -2;
				count++;
			}
			else//找尋結束的點 
			{
				for (int j = i + 1; j < up_col.size(); j++)
				{
					if (up_col[j] == key)
					{
						line_end = j;
						break;
					}
					else if (down_col[j] == key)
					{
						line_end = j;
						break;
					}
				}
				if (line_end > 0)
				{
					pin_set[key].line_set.push_back(count);
					abc.push_back(line(line_start, line_end, key));
					count++;
				}

			}
		}
		if (down_col[i] > 0)//代表這個位置有線的起點 (在下列)
		{
			line_start = i;
			line_end = 0;
			key = down_col[i];
			for (int j = i + 1; j < up_col.size(); j++)
			{
				if (up_col[j] == key)
				{
					line_end = j;
					break;
				}
				else if (down_col[j] == key)
				{
					line_end = j;
					break;
				}
			}
			if (line_end > 0)
			{
				pin_set[key].line_set.push_back(count);
				abc.push_back(line(line_start, line_end, key));
				count++;
			}
		}
	}
	/////////檢驗line對不對///////////////	
	//for (int i = 1; i <= max; i++)
	//{
	//	int line_num;
	//	cout << "pin: " << i << endl;
	//	for (int j = 0; j < pin_set[i].line_set.size(); j++)
	//	{
	//		line_num = pin_set[i].line_set[j];
	//		cout << "line: " << line_num << "  start: " << abc[line_num].start << "  end: " << abc[line_num].end << endl;
	//	}
	//}
	/////////////////////////////////////	
	//////////////排出constraint圖/////////////
	for (int i = 0; i < abc.size(); i++)
	{
		if (abc[i].num == up_col[abc[i].start])//開頭
		{
			if (down_col[abc[i].start] > 0)
			{
				if (i + 1 < abc.size() && abc[i + 1].start == abc[i].start&&abc[i+1].num != abc[i].num)
				{
					abc[i].downspring.push_back(i+ 1);
					abc[i+1].upspring.push_back(i);
					abc[i+1].up++;
				}
				for (int j = 0; j < abc.size(); j++)
				{
					if (abc[j].end == abc[i].start&&abc[j].num!=abc[i].num)
					{
						abc[i].downspring.push_back(j);
						abc[j].upspring.push_back(i);
						abc[j].up++;
						break;
					}
				}
			}
		}
		if (abc[i].num == up_col[abc[i].end])//結尾
		{
			//cout << abc[i].num << " line: " << i<<" end: "<< abc[i].end <<endl;
			if (down_col[abc[i].end] > 0)
			{
				for (int j = 0; j < abc.size(); j++)
				{
					if (abc[j].end == abc[i].end&&j!=i && abc[j].num != abc[i].num)
					{
						//cout << "type2: line: " << j << endl;
						abc[i].downspring.push_back(j);
						abc[j].upspring.push_back(i);
						abc[j].up++;
						//cout << "i: " << i << "j: " << j << endl;
					}
				}
				for (int j = i + 1; j < abc.size(); j++)
				{
					if (abc[j].start == abc[i].end)
					{
						//cout << "type1: line: " << j << endl;
						if (abc[j].num != abc[i].num)
						{
							abc[i].downspring.push_back(j);
							abc[j].upspring.push_back(i);
							abc[j].up++;
						}
					}
				}
			}
		}
	}
	/////////////////////////////////////////
	/////////檢驗constraint對不對///////////////	

	//for(int i=0;i<abc.size();i++)
	//{
	//	cout << "line: " << i << endl<<abc[i].up << " upspring: ";
	//	for (int j = 0; j < abc[i].upspring.size(); j++)
	//	{
	//		cout << abc[i].upspring[j] << " ";
	//	}
	//	cout << endl<< "downspring: ";
	//	for (int j = 0; j < abc[i].downspring.size(); j++)
	//	{
	//		cout << abc[i].downspring[j] << " ";
	//	}
	//	cout << endl;

	//}
	//////////////////////////////////////////////////////
	///////////////////畫圖///////////////////////////////
	count = 0;
	for (int i = 0; i < abc.size(); i++)
	{
		if (abc[i].track > -2)
		{
			count++;
		}
	}
	int track = 0;
	int watermark = -1;
	vector <int> move;
	while (count > 0)
	{
		for (int i = 0; i < abc.size(); i++)
		{
			if (abc[i].track ==-1 && abc[i].up <= 0&&abc[i].start>=watermark)
			{
				abc[i].track = track;
				watermark = abc[i].end;
				count--;
				move.push_back(i);
			}
		}
		while(!move.empty())
		{
			for (int j = 0; j < abc[move[0]].downspring.size(); j++)
			{
				abc[abc[move[0]].downspring[j]].up--;
			}
			move.erase(move.begin());
		}
		if (watermark == -1)
		{
			int size = abc.size();
			int pin_num;
			for (int i = 0; i < size; i++)
			{
				if (abc[i].track < 0&&abc[i].end-abc[i].start>1)
				{
					abc.push_back(line(abc[i].start+1, abc[i].end, abc[i].num));
					pin_set[abc[i].num].line_set.push_back(size);
					abc[i].end = abc[i].start + 1;
					if (up_col[abc[size].end] == abc[size].num)//結尾在up的地方-->新的downspring
					{
						for (int j = 0; j < abc[i].downspring.size(); j++)
						{
							if (abc[abc[i].downspring[j]].track < 0)
							{
								if (abc[size].end == abc[abc[i].downspring[j]].start || abc[size].end == abc[abc[i].downspring[j]].end)
								{
									abc[size].downspring.push_back(abc[i].downspring[j]);
									for (int k = 0; k < abc[abc[i].downspring[j]].upspring.size(); k++)
									{
										if (abc[abc[i].downspring[j]].upspring[k] == i)
											abc[abc[i].downspring[j]].upspring[k] = size;
									}
									abc[i].downspring.erase(abc[i].downspring.begin() + j);
									j--;
								}
							}
						}
					}
					else if (down_col[abc[size].end] == abc[size].num)
					{
						for (int j = 0; j < abc[i].upspring.size(); j++)
						{
							if (abc[abc[i].upspring[j]].track < 0)
							{
								if (abc[size].end == abc[abc[i].upspring[j]].start || abc[size].end == abc[abc[i].upspring[j]].end)
								{
									abc[size].upspring.push_back(abc[i].upspring[j]);
									abc[size].up++;
									for (int k = 0; k < abc[abc[i].upspring[j]].downspring.size(); k++)
									{
										if (abc[abc[i].upspring[j]].downspring[k] == i)
											abc[abc[i].upspring[j]].downspring[k] = size;
									}
									abc[i].upspring.erase(abc[i].upspring.begin() + j);
									abc[i].up--;
									j--;
								}
							}
						}
					}
					//cout << "line: " << i << endl << abc[i].up << " upspring: ";
					//for (int j = 0; j < abc[i].upspring.size(); j++)
					//{
					//	cout << abc[i].upspring[j] << " ";
					//}
					//cout << endl << "downspring: ";
					//for (int j = 0; j < abc[i].downspring.size(); j++)
					//{
					//	cout << abc[i].downspring[j] << " ";
					//}
					//cout << endl;
					//cout << "line: " << size << endl << abc[size].up << " upspring: ";
					//for (int j = 0; j < abc[size].upspring.size(); j++)
					//{
					//	cout << abc[size].upspring[j] << " ";
					//}
					//cout << endl << "downspring: ";
					//for (int j = 0; j < abc[size].downspring.size(); j++)
					//{
					//	cout << abc[size].downspring[j] << " ";
					//}
					//cout << endl;
					count++;
					break;
				}
			}
			//cout << endl;
			//for (int j = 0; j < abc.size(); j++)
			//{
			//	cout << abc[j].up << " ";
			//}
			//cout << endl;
			//for (int j = 0; j < abc.size(); j++)
			//{
			//	cout << abc[j].track << " ";
			//}
			//cout << endl;
			//cout << endl;
		}
		else
		{
			track++;
			watermark = -1;
		}
	}
	int track_max = track;
	int line_num;
	for (int i = 1; i <= max; i++)
	{
		if (pin_set[i].line_set.size() > 0)
		{
			outfile << ".begin ";
			outfile << i << endl;
			//排序
			for (int j = pin_set[i].line_set.size() - 1; j >0; j--)
			{
				for (int k = 0; k <j; k++)
				{
					if (abc[pin_set[i].line_set[k]].start > abc[pin_set[i].line_set[k+1]].start)
					{
						line_num = pin_set[i].line_set[k];
						pin_set[i].line_set[k] = pin_set[i].line_set[k + 1];
						pin_set[i].line_set[k + 1] = line_num;
					}
				}
			}
			//先印完水平線
			for (int j = 0; j < pin_set[i].line_set.size(); j++)
			{
				line_num = pin_set[i].line_set[j];
				if (abc[line_num].track == -2)
				{
					outfile << ".V " << abc[line_num].end << " " << "0" << " " << abc[line_num].end << " " << track_max + 1 << endl;
					continue;
				}
				outfile << ".H " << abc[line_num].start << " " << track_max - abc[line_num].track << " " << abc[line_num].end << " " << track_max - abc[line_num].track << endl;
			}
			//第一條垂直線
			if (up_col[abc[pin_set[i].line_set[0]].start] == abc[pin_set[i].line_set[0]].num)
			{
				if(abc[pin_set[i].line_set[0]].track!=-2)
					outfile << ".V " << abc[pin_set[i].line_set[0]].start << " " << track_max - abc[pin_set[i].line_set[0]].track << " " << abc[pin_set[i].line_set[0]].start << " " << track_max + 1 << endl;
			}
			else
			{
				outfile << ".V " << abc[pin_set[i].line_set[0]].start << " " << "0" << " " << abc[pin_set[i].line_set[0]].start << " " << track_max - abc[pin_set[i].line_set[0]].track << endl;
			}
			//中間的垂直線
			for (int j = 1; j < pin_set[i].line_set.size(); j++)
			{
				//連到上面
				if (up_col[abc[pin_set[i].line_set[j]].start] == abc[pin_set[i].line_set[j]].num)
				{
					if (abc[pin_set[i].line_set[j - 1]].track < abc[pin_set[i].line_set[j]].track)
					{
						if(abc[pin_set[i].line_set[j-1]].track != -2)
							outfile << ".V " << abc[pin_set[i].line_set[j]].start << " " << track_max - abc[pin_set[i].line_set[j]].track << " " << abc[pin_set[i].line_set[j]].start << " " << track_max + 1 << endl;
					}
					else if(abc[pin_set[i].line_set[j]].track != -2)
					{
						outfile << ".V " << abc[pin_set[i].line_set[j]].start << " " << track_max - abc[pin_set[i].line_set[j-1]].track << " " << abc[pin_set[i].line_set[j]].start << " " << track_max + 1 << endl;
					}

				}
				//連到下面
				else if(down_col[abc[pin_set[i].line_set[j]].start] == abc[pin_set[i].line_set[j]].num)
				{
					if (abc[pin_set[i].line_set[j - 1]].track < abc[pin_set[i].line_set[j]].track)
					{
						if(abc[pin_set[i].line_set[j - 1]].track != -2)
							outfile << ".V " << abc[pin_set[i].line_set[j]].start << " " << "0" << " " << abc[pin_set[i].line_set[j]].start << " " << track_max - abc[pin_set[i].line_set[j-1]].track << endl;
					}
					else if(abc[pin_set[i].line_set[j]].track != -2)
					{
						outfile << ".V " << abc[pin_set[i].line_set[j]].start << " " << "0" << " " << abc[pin_set[i].line_set[j]].start << " " << track_max - abc[pin_set[i].line_set[j]].track << endl;
					}
				}
				//dogleg
				else
				{
					if (abc[pin_set[i].line_set[j - 1]].track < abc[pin_set[i].line_set[j]].track)
					{
						outfile << ".V " << abc[pin_set[i].line_set[j]].start << " " << track_max - abc[pin_set[i].line_set[j]].track << " " << abc[pin_set[i].line_set[j]].start << " " << track_max - abc[pin_set[i].line_set[j-1]].track << endl;
					}
					else
					{
						outfile << ".V " << abc[pin_set[i].line_set[j]].start << " " << track_max - abc[pin_set[i].line_set[j-1]].track << " " << abc[pin_set[i].line_set[j]].start << " " << track_max - abc[pin_set[i].line_set[j]].track << endl;
					}
				}
			}
			//最後的垂直線
			line_num = pin_set[i].line_set[pin_set[i].line_set.size()-1];
			if (abc[line_num].track == -2)
			{
				;
			}
			else if (up_col[abc[line_num].end] == abc[line_num].num)
			{
				outfile << ".V " << abc[line_num].end << " " << track_max - abc[line_num].track << " " << abc[line_num].end << " " << track_max + 1 << endl;
			}
			else
			{
				outfile << ".V " << abc[line_num].end << " " << "0" << " " << abc[line_num].end << " " << track_max - abc[line_num].track << endl;
			}
			outfile << ".end" << endl;
		}

		
	}
	outfile.close();
	file.close();

	return 0;
}
