#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <conio.h>
#include <limits>
using namespace std;

//==================== 管理员类（封装，私有数据+公有接口）====================
class Admin
{
private:
    string userName;
    string passWord;
public:
    //无参构造
    Admin() : userName(""), passWord("") {}
    //有参构造
    Admin(string u, string p)
    {
        userName = u;
        passWord = p;
    }

    void setName(string u)
    {
        userName = u;
    }

    void setPwd(string p)
    {
        passWord = p;
    }

    string getName() const
    {
        return userName;
    }

    string getPwd() const
    {
        return passWord;
    }

    //账号密码比对
    bool verify(string u, string p) const
    {
        if (userName == u && passWord == p)
            return true;
        return false;
    }
};

//==================== 班级实体类 ====================
class ClassInfo
{
private:
    string className;
public:
    ClassInfo() : className("") {}
    ClassInfo(string c)
    {
        className = c;
    }

    void setClass(string c)
    {
        className = c;
    }

    string getClass() const
    {
        return className;
    }
};

//==================== 学生实体类（核心OOP，私有成员、构造自动算分）====================
class Student
{
private:
    string stuId;
    string stuName;
    string belongClass;
    double mathScore;
    double engScore;
    double cppScore;
    double totalScore;
    double avgScore;

    //私有内部方法：计算总分平均分
    void calculate()
    {
        totalScore = mathScore + engScore + cppScore;
        avgScore = totalScore / 3.0;
    }
public:
    Student()
    {
        stuId = "";
        stuName = "";
        belongClass = "";
        mathScore = 0;
        engScore = 0;
        cppScore = 0;
        totalScore = 0;
        avgScore = 0;
    }

    Student(string id, string name, string cls, double m, double e, double c)
    {
        stuId = id;
        stuName = name;
        belongClass = cls;
        mathScore = m;
        engScore = e;
        cppScore = c;
        calculate();
    }

    //修改姓名
    void setName(string name)
    {
        stuName = name;
    }

    //修改所属班级
    void setBelong(string cls)
    {
        belongClass = cls;
    }

    //修改三科成绩并自动重算分数
    void setAllScore(double m, double e, double c)
    {
        mathScore = m;
        engScore = e;
        cppScore = c;
        calculate();
    }

    string getId() const
    {
        return stuId;
    }

    string getName() const
    {
        return stuName;
    }

    string getBelong() const
    {
        return belongClass;
    }

    double getMath() const
    {
        return mathScore;
    }

    double getEng() const
    {
        return engScore;
    }

    double getCpp() const
    {
        return cppScore;
    }

    double getTotal() const
    {
        return totalScore;
    }

    double getAvg() const
    {
        return avgScore;
    }
};

//==================== 系统核心管理类（整合全部业务，无全局变量）====================
class ScoreManager
{
private:
    vector<Admin> adminData;
    vector<ClassInfo> classData;
    vector<Student> stuData;
    bool loginFlag;
    string loginUser;

    //私有文件读写函数
    void loadAdminFile();
    void saveAdminFile();
    void loadClassFile();
    void saveClassFile();
    void loadStudentFile();
    void saveStudentFile();

    //工具私有函数
    void clearInputBuf();
    string inputHidePwd();
public:
    //构造函数：启动加载全部文件
    ScoreManager()
    {
        loginFlag = false;
        loginUser = "";
        loadAdminFile();
        loadClassFile();
        loadStudentFile();
    }

    //析构函数：退出自动保存所有数据
    ~ScoreManager()
    {
        saveAdminFile();
        saveClassFile();
        saveStudentFile();
    }

    //账号相关接口
    bool adminLogin();
    void adminRegister();
    bool getLoginStatus();
    string getLoginName();

    //班级相关接口
    bool isClassExist(string cName);
    void addNewClass();
    void deleteTargetClass();
    void showAllClassList();
    bool classHasStudent(string cName);

    //学生相关接口
    bool isIdRepeat(string id);
    void addNewStudent();
    void showAllStudentList();
    void showStudentByClassFilter();
    void searchStudentById();
    void modifyStudentInfo();
    void deleteTargetStudent();
    void sortStudentByTotalDesc();
    void classScoreAnalyze();

    //暂停界面
    void pausePage();
};

//==================== 管理类私有文件读写实现 ====================
void ScoreManager::loadAdminFile()
{
    ifstream in("admin.txt");
    if (!in.is_open())
    {
        Admin defaultAdmin("admin", "123456");
        adminData.push_back(defaultAdmin);
        in.close();
        return;
    }
    string u, p;
    while (in >> u >> p)
    {
        Admin temp(u, p);
        adminData.push_back(temp);
    }
    in.close();
}

void ScoreManager::saveAdminFile()
{
    ofstream out("admin.txt");
    for (int i = 0; i < adminData.size(); i++)
    {
        out << adminData[i].getName() << " " << adminData[i].getPwd() << endl;
    }
    out.close();
}

void ScoreManager::loadClassFile()
{
    ifstream in("class.txt");
    if (!in.is_open())
    {
        in.close();
        return;
    }
    string c;
    while (in >> c)
    {
        ClassInfo temp(c);
        classData.push_back(temp);
    }
    in.close();
}

void ScoreManager::saveClassFile()
{
    ofstream out("class.txt");
    for (int i = 0; i < classData.size(); i++)
    {
        out << classData[i].getClass() << endl;
    }
    out.close();
}

void ScoreManager::loadStudentFile()
{
    ifstream in("student.txt");
    if (!in.is_open())
    {
        in.close();
        return;
    }
    string id, name, cls;
    double m, e, c;
    while (in >> id >> name >> cls >> m >> e >> c)
    {
        Student temp(id, name, cls, m, e, c);
        stuData.push_back(temp);
    }
    in.close();
}

void ScoreManager::saveStudentFile()
{
    ofstream out("student.txt");
    for (int i = 0; i < stuData.size(); i++)
    {
        Student s = stuData[i];
        out << s.getId() << " " << s.getName() << " " << s.getBelong()
            << " " << s.getMath() << " " << s.getEng() << " " << s.getCpp() << endl;
    }
    out.close();
}

//==================== 管理类私有工具函数 ====================
void ScoreManager::clearInputBuf()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string ScoreManager::inputHidePwd()
{
    string pwd;
    char ch;
    while ((ch = _getch()) != '\r')
    {
        if (ch == '\b')
        {
            if (!pwd.empty())
            {
                pwd.pop_back();
                cout << "\b \b";
            }
        }
        else
        {
            pwd += ch;
            cout << "*";
        }
    }
    return pwd;
}

void ScoreManager::pausePage()
{
    cout << "\n按任意键继续操作......";
    _getch();
    system("cls");
}

//==================== 账号功能实现 ====================
bool ScoreManager::adminLogin()
{
    clearInputBuf();
    string user, pwd;
    cout << "============管理员登录界面============\n";
    cout << "请输入用户名：";
    cin >> user;
    cout << "请输入密码：";
    pwd = inputHidePwd();
    cout << endl;

    for (int i = 0; i < adminData.size(); i++)
    {
        if (adminData[i].verify(user, pwd))
        {
            loginFlag = true;
            loginUser = user;
            cout << "登录成功！欢迎您，" << user << endl;
            pausePage();
            return true;
        }
    }
    cout << "用户名或密码错误，登录失败！" << endl;
    pausePage();
    return false;
}

void ScoreManager::adminRegister()
{
    clearInputBuf();
    string user, pwd1, pwd2;
    cout << "============新管理员注册============\n";
    cout << "设置用户名：";
    cin >> user;

    //查重
    for (int i = 0; i < adminData.size(); i++)
    {
        if (adminData[i].getName() == user)
        {
            cout << "该用户名已被注册，无法重复创建！" << endl;
            pausePage();
            return;
        }
    }

    cout << "设置登录密码：";
    pwd1 = inputHidePwd();
    cout << "\n确认密码：";
    pwd2 = inputHidePwd();
    cout << endl;

    if (pwd1 != pwd2)
    {
        cout << "两次输入密码不一致，注册终止！" << endl;
        pausePage();
        return;
    }

    Admin newAdmin(user, pwd1);
    adminData.push_back(newAdmin);
    saveAdminFile();
    cout << "账号注册完成，请返回登录！" << endl;
    pausePage();
}

bool ScoreManager::getLoginStatus()
{
    return loginFlag;
}

string ScoreManager::getLoginName()
{
    return loginUser;
}

//==================== 班级功能实现 ====================
bool ScoreManager::isClassExist(string cName)
{
    for (int i = 0; i < classData.size(); i++)
    {
        if (classData[i].getClass() == cName)
            return true;
    }
    return false;
}

bool ScoreManager::classHasStudent(string cName)
{
    for (int i = 0; i < stuData.size(); i++)
    {
        if (stuData[i].getBelong() == cName)
            return true;
    }
    return false;
}

void ScoreManager::addNewClass()
{
    clearInputBuf();
    string name;
    cout << "============新增班级============\n";
    cout << "输入班级名称：";
    cin >> name;

    if (isClassExist(name))
    {
        cout << "班级已存在，禁止重复添加！" << endl;
        pausePage();
        return;
    }

    ClassInfo newCls(name);
    classData.push_back(newCls);
    saveClassFile();
    cout << "班级添加成功！" << endl;
    pausePage();
}

void ScoreManager::deleteTargetClass()
{
    clearInputBuf();
    string name;
    char opt;
    cout << "============删除班级============\n";
    cout << "输入要删除的班级名称：";
    cin >> name;

    if (!isClassExist(name))
    {
        cout << "不存在该班级！" << endl;
        pausePage();
        return;
    }

    if (classHasStudent(name))
    {
        cout << "警告：该班级下存在学生，不允许删除！" << endl;
        pausePage();
        return;
    }

    cout << "确认删除班级[" << name << "]？(y/n)";
    cin >> opt;
    if (opt != 'y' && opt != 'Y')
    {
        cout << "已取消删除操作" << endl;
        pausePage();
        return;
    }

    for (auto it = classData.begin(); it != classData.end(); it++)
    {
        if (it->getClass() == name)
        {
            classData.erase(it);
            break;
        }
    }
    saveClassFile();
    cout << "班级删除完成！" << endl;
    pausePage();
}

void ScoreManager::showAllClassList()
{
    cout << "============全部班级列表============\n";
    if (classData.empty())
    {
        cout << "暂无任何班级信息！" << endl;
        pausePage();
        return;
    }
    for (int i = 0; i < classData.size(); i++)
    {
        cout << i + 1 << ". " << classData[i].getClass() << endl;
    }
    pausePage();
}

//==================== 学生功能实现 ====================
bool ScoreManager::isIdRepeat(string id)
{
    for (int i = 0; i < stuData.size(); i++)
    {
        if (stuData[i].getId() == id)
            return true;
    }
    return false;
}

void ScoreManager::addNewStudent()
{
    clearInputBuf();
    string id, name, cls;
    double m, e, c;
    cout << "============添加学生信息============\n";
    cout << "输入学号：";
    cin >> id;
    if (isIdRepeat(id))
    {
        cout << "学号已存在，无法新增！" << endl;
        pausePage();
        return;
    }
    cout << "输入学生姓名：";
    cin >> name;
    cout << "输入所属班级：";
    cin >> cls;
    if (!isClassExist(cls))
    {
        cout << "输入班级不存在，请先创建班级！" << endl;
        pausePage();
        return;
    }
    cout << "高数成绩：";
    cin >> m;
    cout << "英语成绩：";
    cin >> e;
    cout << "C++成绩：";
    cin >> c;
    if (m < 0 || m > 100 || e < 0 || e > 100 || c < 0 || c > 100)
    {
        cout << "成绩必须介于0~100之间！添加失败" << endl;
        pausePage();
        return;
    }
    Student newStu(id, name, cls, m, e, c);
    stuData.push_back(newStu);
    saveStudentFile();
    cout << "学生信息录入完成，自动绑定班级：" << cls << endl;
    pausePage();
}

void ScoreManager::showAllStudentList()
{
    cout << "====================全部学生成绩表====================\n";
    if (stuData.empty())
    {
        cout << "系统暂无学生数据！" << endl;
        pausePage();
        return;
    }
    cout << left << setw(10) << "学号"
         << setw(10) << "姓名"
         << setw(12) << "班级"
         << setw(8) << "高数"
         << setw(8) << "英语"
         << setw(8) << "C++"
         << setw(8) << "总分"
         << setw(8) << "均分" << endl;
    cout << "--------------------------------------------------------\n";
    for (int i = 0; i < stuData.size(); i++)
    {
        Student s = stuData[i];
        cout << left << setw(10) << s.getId()
             << setw(10) << s.getName()
             << setw(12) << s.getBelong()
             << setw(8) << s.getMath()
             << setw(8) << s.getEng()
             << setw(8) << s.getCpp()
             << setw(8) << fixed << setprecision(1) << s.getTotal()
             << setw(8) << fixed << setprecision(2) << s.getAvg() << endl;
    }
    pausePage();
}

void ScoreManager::showStudentByClassFilter()
{
    clearInputBuf();
    string cName;
    cout << "============按班级筛选学生============\n";
    cout << "输入查询班级：";
    cin >> cName;

    if (!isClassExist(cName))
    {
        cout << "该班级不存在！" << endl;
        pausePage();
        return;
    }

    bool hasData = false;
    cout << "\n【" << cName << "】班级学生信息：\n";
    for (int i = 0; i < stuData.size(); i++)
    {
        Student s = stuData[i];
        if (s.getBelong() == cName)
        {
            hasData = true;
            cout << "学号：" << s.getId() << " 姓名：" << s.getName()
                 << " 总分：" << fixed << setprecision(1) << s.getTotal()
                 << " 平均分：" << fixed << setprecision(2) << s.getAvg() << endl;
        }
    }
    if (!hasData)
        cout << "该班级暂无学生记录！" << endl;
    pausePage();
}

void ScoreManager::searchStudentById()
{
    clearInputBuf();
    string id;
    cout << "============学号精准查询============\n";
    cout << "输入待查学号：";
    cin >> id;

    for (int i = 0; i < stuData.size(); i++)
    {
        Student s = stuData[i];
        if (s.getId() == id)
        {
            cout << "\n查询结果详情：\n";
            cout << "学号：" << s.getId() << endl;
            cout << "姓名：" << s.getName() << endl;
            cout << "所属班级：" << s.getBelong() << endl;
            cout << "高数：" << s.getMath() << " 英语：" << s.getEng() << " C++：" << s.getCpp() << endl;
            cout << "总分：" << fixed << setprecision(1) << s.getTotal()
                 << " 平均分：" << fixed << setprecision(2) << s.getAvg() << endl;
            pausePage();
            return;
        }
    }
    cout << "未查询到对应学号学生！" << endl;
    pausePage();
}

void ScoreManager::modifyStudentInfo()
{
    clearInputBuf();
    string id, newName, newCls;
    double m, e, c;
    cout << "============修改学生信息============\n";
    cout << "输入待修改学号：";
    cin >> id;

    for (int i = 0; i < stuData.size(); i++)
    {
        if (stuData[i].getId() == id)
        {
            cout << "原姓名：" << stuData[i].getName() << " 输入新姓名：";
            cin >> newName;
            cout << "原班级：" << stuData[i].getBelong() << " 输入新班级：";
            cin >> newCls;

            if (!isClassExist(newCls))
            {
                cout << "目标班级不存在，修改终止！" << endl;
                pausePage();
                return;
            }

            cout << "新高数成绩：";
            cin >> m;
            cout << "新英语成绩：";
            cin >> e;
            cout << "新C++成绩：";
            cin >> c;

            if (m < 0 || m > 100 || e < 0 || e > 100 || c < 0 || c > 100)
            {
                cout << "成绩数值非法，修改失败！" << endl;
                pausePage();
                return;
            }

            stuData[i].setName(newName);
            stuData[i].setBelong(newCls);
            stuData[i].setAllScore(m, e, c);
            saveStudentFile();
            cout << "学生信息修改成功，已更换班级：" << newCls << endl;
            pausePage();
            return;
        }
    }
    cout << "不存在该学号学生！" << endl;
    pausePage();
}

void ScoreManager::deleteTargetStudent()
{
    clearInputBuf();
    string id;
    char opt;
    cout << "============删除学生记录============\n";
    cout << "输入待删除学号：";
    cin >> id;

    for (auto it = stuData.begin(); it != stuData.end(); it++)
    {
        if (it->getId() == id)
        {
            cout << "确认删除学生【" << it->getName() << "】？(y/n)";
            cin >> opt;
            if (opt == 'y' || opt == 'Y')
            {
                stuData.erase(it);
                saveStudentFile();
                cout << "学生数据删除完成！" << endl;
            }
            else
                cout << "取消删除操作" << endl;
            pausePage();
            return;
        }
    }
    cout << "未找到该学生学号！" << endl;
    pausePage();
}

void ScoreManager::sortStudentByTotalDesc()
{
    if (stuData.empty())
    {
        cout << "暂无学生数据，无法排序！" << endl;
        pausePage();
        return;
    }
    sort(stuData.begin(), stuData.end(), [](Student a, Student b) {
        return a.getTotal() > b.getTotal();
    });
    saveStudentFile();
    cout << "全部学生已按总分降序排序完成！\n";
    showAllStudentList();
}

void ScoreManager::classScoreAnalyze()
{
    clearInputBuf();
    string cName;
    cout << "============班级成绩统计分析============\n";
    cout << "输入统计班级名称：";
    cin >> cName;

    if (!isClassExist(cName))
    {
        cout << "班级不存在，无法统计！" << endl;
        pausePage();
        return;
    }

    vector<Student> tempList;
    for (int i = 0; i < stuData.size(); i++)
    {
        if (stuData[i].getBelong() == cName)
            tempList.push_back(stuData[i]);
    }

    if (tempList.empty())
    {
        cout << "该班级无学生，无统计数据！" << endl;
        pausePage();
        return;
    }

    int totalNum = tempList.size();
    double mSum = 0, eSum = 0, cSum = 0;
    double mMax = 0, eMax = 0, cMax = 0;
    double mMin = 100, eMin = 100, cMin = 100;

    for (Student s : tempList)
    {
        mSum += s.getMath();
        eSum += s.getEng();
        cSum += s.getCpp();
        mMax = max(mMax, s.getMath());
        eMax = max(eMax, s.getEng());
        cMax = max(cMax, s.getCpp());
        mMin = min(mMin, s.getMath());
        eMin = min(eMin, s.getEng());
        cMin = min(cMin, s.getCpp());
    }

    cout << "\n班级【" << cName << "】总人数：" << totalNum << endl;
    cout << left << setw(8) << "科目" << setw(10) << "平均分" << setw(8) << "最高分" << setw(8) << "最低分" << endl;
    cout << left << setw(8) << "高数"
         << setw(10) << fixed << setprecision(2) << mSum / totalNum
         << setw(8) << mMax << setw(8) << mMin << endl;
    cout << left << setw(8) << "英语"
         << setw(10) << fixed << setprecision(2) << eSum / totalNum
         << setw(8) << eMax << setw(8) << eMin << endl;
    cout << left << setw(8) << "C++"
         << setw(10) << fixed << setprecision(2) << cSum / totalNum
         << setw(8) << cMax << setw(8) << cMin << endl;
    pausePage();
}

//==================== 菜单打印函数 ====================
void printMainMenu()
{
    system("cls");
    cout << "====================班级学生成绩管理系统====================\n";
    cout << "1.管理员登录        2.新管理员注册\n";
    cout << "3.班级信息管理      4.学生成绩管理\n";
    cout << "0.保存全部数据并退出系统\n";
    cout << "============================================================\n";
    cout << "请输入功能编号：";
}

void printClassMenu()
{
    system("cls");
    cout << "============班级管理子菜单============\n";
    cout << "1.新增班级  2.查看全部班级  3.删除班级  0.返回首页\n";
    cout << "请输入操作序号：";
}

void printStuMenu()
{
    system("cls");
    cout << "============学生成绩管理子菜单============\n";
    cout << "1.添加学生      2.查看全部学生    3.按班级筛选\n";
    cout << "4.学号查询      5.修改学生信息    6.删除学生\n";
    cout << "7.总分降序排序  8.班级成绩统计    0.返回首页\n";
    cout << "请输入操作序号：";
}

//==================== 程序主入口 ====================
int main()
{
    ScoreManager sys;
    int option;
    while (true)
    {
        printMainMenu();
        cin >> option;
        system("cls");
        if (option == 0)
        {
            cout << "所有数据自动保存完毕，系统正常退出！\n";
            sys.pausePage();
            break;
        }
        else if (option == 1)
        {
            sys.adminLogin();
        }
        else if (option == 2)
        {
            sys.adminRegister();
        }
        else if (option == 3)
        {
            if (!sys.getLoginStatus())
            {
                cout << "权限不足！请先登录管理员账号\n";
                sys.pausePage();
                continue;
            }
            int cOpt;
            while (true)
            {
                printClassMenu();
                cin >> cOpt;
                system("cls");
                if (cOpt == 0) break;
                if (cOpt == 1) sys.addNewClass();
                else if (cOpt == 2) sys.showAllClassList();
                else if (cOpt == 3) sys.deleteTargetClass();
                else
                {
                    cout << "输入序号无效！\n";
                    sys.pausePage();
                }
            }
        }
        else if (option == 4)
        {
            if (!sys.getLoginStatus())
            {
                cout << "权限不足！请先登录管理员账号\n";
                sys.pausePage();
                continue;
            }
            int sOpt;
            while (true)
            {
                printStuMenu();
                cin >> sOpt;
                system("cls");
                if (sOpt == 0) break;
                if (sOpt == 1) sys.addNewStudent();
                else if (sOpt == 2) sys.showAllStudentList();
                else if (sOpt == 3) sys.showStudentByClassFilter();
                else if (sOpt == 4) sys.searchStudentById();
                else if (sOpt == 5) sys.modifyStudentInfo();
                else if (sOpt == 6) sys.deleteTargetStudent();
                else if (sOpt == 7) sys.sortStudentByTotalDesc();
                else if (sOpt == 8) sys.classScoreAnalyze();
                else
                {
                    cout << "输入功能编号不存在！\n";
                    sys.pausePage();
                }
            }
        }
        else
        {
            cout << "输入菜单编号错误，请重新选择！\n";
            sys.pausePage();
        }
    }
    return 0;
}
