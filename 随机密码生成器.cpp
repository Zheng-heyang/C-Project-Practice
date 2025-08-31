#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include <stdexcept>
using namespace std;

class PasswordGenerator
{
private:
	random_device rd;
	mt19937 gen;

	const string lowercase = "abcdefghijklmnopqrstuvwxyz";
	const string uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	const string digits = "0123456789";
	const string symbols = "!@#$%^&*()-_=+[]{}|;:,.<>?/";

	bool use_lowercase;
	bool use_uppercase;
	bool use_digits;
	bool use_symbols;

public:
	PasswordGenerator(bool lower = true, bool upper = true, bool digit = true, bool symbol = true)
		: gen(rd()), use_lowercase(lower), use_uppercase(upper), use_digits(digit), use_symbols(symbol) 
	{
		if (!use_lowercase && !use_uppercase && !use_digits && !use_symbols) {
			throw invalid_argument("至少需要选择一种字符类型");
		}
	}

	string generate(int length)
	{
		if (length <= 0) throw invalid_argument("密码长度必须大于0");

		string char_pool;
		if (use_lowercase) char_pool += lowercase;
		if (use_uppercase) char_pool += uppercase;
		if (use_digits) char_pool += digits;
		if (use_symbols) char_pool += symbols;

		if (char_pool.empty()) throw runtime_error("没有可用的字符类型");

		uniform_int_distribution<> dis(0, char_pool.size() - 1);
		string password;

		for (int i = 0; i < length; i++)
		{
			password += char_pool[dis(gen)];
		}

		//确保密码至少包含一个所选类型的字符
		ensureComplexity(password);

		return password;
	}

private:
	void ensureComplexity(string& password)
	{
		bool has_lower = !use_lowercase;
		bool has_upper = !use_uppercase;
		bool has_digit = !use_digits;
		bool has_symbol = !use_symbols;

		//检查密码是否包含所有要求的字符类型
		for (char c : password)
		{
			if (use_lowercase && !has_lower && lowercase.find(c) != string::npos) has_lower = true;
			if (use_uppercase && !has_upper && uppercase.find(c) != string::npos) has_upper = true;
			if (use_digits && !has_digit && digits.find(c) != string::npos) has_digit = true;
			if (use_symbols && !has_symbol && symbols.find(c) != string::npos) has_symbol = true;
		}

		//如果缺少某种类型，替换随机位置的字符
		vector<pair<bool*, string>> requirements = {
			{&has_lower, lowercase},
			{&has_upper, uppercase},
			{&has_digit, digits},
			{&has_symbol, symbols}
		};

		uniform_int_distribution<> pos_dis(0, password.size() - 1);

		for (auto& req : requirements)
		{
			if (!*(req.first))
			{
				uniform_int_distribution<> char_dis(0, req.second.size() - 1);
				password[pos_dis(gen)] = req.second[char_dis(gen)];
			}
		}
	}
};

int main()
{
	try {
		int length;
		bool use_lower, use_upper, use_digit, use_symbol;

		cout << "随机密码生成器" << endl << endl;
		cout << "请输入密码长度：";
		cin >> length;

		cout << "是否包含小写字母（1-是，0-否）：";
		cin >> use_lower;

		cout << "是否包含大写字母（1-是，0-否）：";
		cin >> use_upper;

		cout << "是否包含数字（1-是，0-否）：";
		cin >> use_digit;

		cout << "是否包含特殊符号（1-是，0-否）：";
		cin >> use_symbol;

		PasswordGenerator generator(use_lower, use_upper, use_digit, use_symbol);
		string password = generator.generate(length);

		cout << "生成的密码：" << password << endl;
	}
	catch (const exception& e) {
		cerr << "错误：" << e.what() << endl;
		return 1;
	}

	return 0;
}