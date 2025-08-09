#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <fstream>
using namespace std;

//クラス

class Task {
private:
    string text_;
    bool done_;

public:
    Task(const string& text, bool done = false) : text_(text), done_(done) {}

    void markAsDone() {
        done_ = true;
    }

    void markAsUndone() {
        done_ = false;
    }

    void print() const {
        cout << (done_ ? "[×] " : "[ ] ") << text_ << endl;
    }

    string for_save() const {
        return (done_ ? "1," : "0,") + text_;
    }
};

class TaskList {
private:
    vector<Task> tasks_;
    string filename_;

public:
    TaskList(const string& filename) : filename_(filename) {
        loadFromFile();
    }

    void addTask(const string& text) {
        tasks_.emplace_back(text);
    }

    void showAllTasks() const {
        cout << "\n--- ToDo List ---" << endl;
        if (tasks_.empty()) {
            cout << "タスクはありません。" << endl;
        }
        else {
            for (size_t i = 0; i < tasks_.size(); ++i) {
                cout << i + 1 << ". ";
                tasks_[i].print();
            }
        }
        cout << "-----------------" << endl;
    }

    void completeTask(size_t index) {
        if (index < tasks_.size()) {
            tasks_[index].markAsDone();
        }
        else {
            cout << "エラー: 無効な番号\n";
        }
    }

    void uncompleteTask(size_t index) {
        if (index < tasks_.size()) {
            tasks_[index].markAsUndone();
        }
        else {
            cout << "エラー: 無効な番号\n";
        }
    }

    void resetAllTasks() {
        tasks_.clear();
        cout << "すべてのタスクをリセット\n";
    }

    void saveToFile() const {
        ofstream outfile(filename_);
        if (!outfile) {
            cerr << "エラー: ファイルを開けませんでした" << filename_ << endl;
            return;
        }

        for (const auto& task : tasks_) {
            outfile << task.for_save() << endl;
        }
        cout << "タスクを " << filename_ << " に保存。\n";
    }

    void loadFromFile() {
        ifstream infile(filename_);
        if (!infile) {
            return;
        }

        string line;
        while (getline(infile, line)) {
            if (line.length() > 2) {
                bool done = (line.substr(0, 1) == "1");
                string text = line.substr(2);
                tasks_.emplace_back(text, done);
            }
        }
    }
};

//----------------------------------------------------
//関数定義

void print_menu() {
    cout << "\n===== ToDo option =====" << endl;
    cout << "1. タスクを追加する" << endl;
    cout << "2. タスクを完了にする" << endl;
    cout << "3. タスクの一覧を表示する" << endl;
    cout << "4. タスクを未完了に戻す" << endl;
    cout << "5. タスクをすべてリセットする" << endl;
    cout << "0. 保存して終了する" << endl;
    cout << "=======================" << endl;
    cout << "操作を選んでください : ";
}

int get_user_choice() {
    int choice = -1;
    cin >> choice;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

string get_task_description() {
    cout << "タスクの内容を入力してください : ";
    string description;
    getline(cin, description);
    return description;
}

//----------------------------------------------------------
//メイン

int main() {
    TaskList my_tasks("todo.txt");
    int choice;

    do {
        print_menu();
        choice = get_user_choice();

        switch (choice) {
        case 1: {
            string desc = get_task_description();
            my_tasks.addTask(desc);
            break;
        }
        case 2: {
            my_tasks.showAllTasks();
            cout << "完了にするタスクの番号 : ";
            int task_num = get_user_choice();
            my_tasks.completeTask(task_num - 1);
            break;
        }
        case 3: {
            my_tasks.showAllTasks();
            break;
        }
        case 4: {
            my_tasks.showAllTasks();
            cout << "未完了に戻すタスクの番号 : ";
            int task_num = get_user_choice();
            my_tasks.uncompleteTask(task_num - 1);
            break;
        }
        case 5: {
            cout << "本当にすべてのタスクをリセットしますか？ ( y / n )で答えてください : ";
            char confirm;
            cin >> confirm;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (confirm == 'y' || confirm == 'Y') {
                my_tasks.resetAllTasks();
            }
            else {
                cout << "リセットをキャンセルしました。\n";
            }
            break;
        }
        case 0: {
            my_tasks.saveToFile();
            cout << "アプリを終了します。\n";
            break;
        }
        default: {
            cout << "エラー: 0から5の番号を入力してください。\n";
            break;
        }
        }
    } while (choice != 0);

    return 0;
}