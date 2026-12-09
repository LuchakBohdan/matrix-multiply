#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>

bool file_exist(const std::string& path){
	std::ifstream f(path);
	return f.good();
}

//функція яка з файлу записує матрицю в пам'ять програми
bool matrix(const std::string& path, std::vector<std::vector<double>>& out)
{
	std::vector<double> tempm;
	//відкрити файл і переписати матрицю в пам'ять комп'ютера
	std::ifstream file(path);
	if (not file) return false;
	std::string line;
	int lineNo = 0;
	while (std::getline(file, line))
	{
		lineNo++;
		std::vector<double> row;
		double value;
		std::istringstream iss(line);
		while (iss >> value) row.push_back(value);
		if (!iss.eof()) {    //якщо токен не дочитався
			std::cerr << path << ":" << lineNo << ": bad number" << std::endl;
			return false;
		}
		if (row.empty()) continue;  // якщо порожній рядок пропустити
		if (not out.empty() && row.size() != out[0].size()){
			std::cerr << path << ":" << lineNo << ": ragged row" << std::endl;
			return false;
		}
		out.push_back(row);
	}
	if (!out.empty()) return true;
	std::cerr << path << ": empty matrix" << std::endl;
	return false;
}

double addition(std::vector<double> v)
{
	double r = 0;
	for (double& i : v)
	{
		r += i;
	}
	return r;
}

template <typename T>
void show_matrix(std::vector<std::vector<T>> m) {
	for (int r = 0; r < m.size(); r++)
	{
		for (int c = 0; c < m[0].size(); c++)
		{
			std::cout << m[r][c] << ' ';
		}
		std::cout << std::endl;
	}
}

int main()
{
	//перевірка чи є файли
	if (!file_exist("1.txt") or !file_exist("2.txt")) {
		std::cout << "you need 2 files with these names:\n1.txt\n2.txt" << std::endl;
		return 1;
	}
	std::vector<std::vector<double>> m1, m2;

	if (!matrix("1.txt", m1) || !matrix("2.txt", m2)){
		return 1;
	}
	
	//надрукувати матрицю 1 в консолі
	std::cout << "matrix 1:" << std::endl;
	show_matrix(m1);
	//надрукувати матрицю 2 в консолі
	std::cout << "matrix 2:" << std::endl;
	show_matrix(m2);
	//Перевірити чи множення матриць може бути
	if (m1[0].size() != m2.size()) 
	{
		std::cout << "impossible";
		return 1;
	}
	//порахувати і записати результат множення матриць у файл
	std::vector<std::vector<double>> result_m;
	std::vector<double> row;
	std::vector<double> temp_m;
	double temp;
	int r2{ 0 }, c2{ 0 };
	for (int r = 0; r < m1.size(); r++)
	{
		c2 = 0;
		while (c2 < m2[0].size())
		{
			r2 = 0;
			for (int c = 0; c < m1[0].size(); c++)					
			{
				temp_m.push_back(m1[r][c] * m2[r2][c2]);
				r2++;
			}
			temp = addition(temp_m);		//порахувати суму
			row.push_back(temp);
			temp_m.clear();

			c2++;
		}
		result_m.push_back(row);
		row.clear();
	}
	
	std::cout << "\n\nresult:\n";
	show_matrix(result_m);

	std::fstream result;
	result.open("result.txt", std::ios::out);
	for (int r = 0; r < result_m.size(); r++)
	{
		for (int c = 0; c < result_m[0].size(); c++)
		{
			result << result_m[r][c];
			result << ' ';
		}
		result << '\n';
	}
	result.close();
	return 0;
}