#include "counter.h"
#include "ui_counter.h"

Counter::Counter(QWidget *parent) : QWidget(parent), ui(new Ui::Counter) {
    ui->setupUi(this);

    connect(ui->CurrentFile, &QPushButton::clicked, this, &Counter::count);
    connect(ui->Copy, &QPushButton::clicked, this, &Counter::toClipBoard);
}

Counter::~Counter() {
    delete ui;
}

void Counter::loadFrom() {
    return;
}

void Counter::loadCurr(std::string str, QString ft) {
    s = str;
    fileType = ft;
}

void Counter::count()  {
    dict.clear();
    int len = s.length();
    std::string tmp;
    for (int i = 0; i < len; i++)  {
        if (isalpha(s[i])) {
            tmp += s[i];
        } else {
            if (tmp.empty()) continue;
            dict[tmp]++;
            tmp.clear();
        }
    }

    std::transform(tmp.begin(), tmp.begin(),  tmp.end(), ::tolower);

    if (!tmp.empty()) dict[tmp]++;

    std::vector<std::pair<std::string, int>> vec(dict.begin(), dict.end());

    std::sort(vec.begin(), vec.end(), [](const std::pair<std::string, int> &a, const std::pair<std::string, int> &b) {
        return a.second > b.second;
    });


    std::string res;
    if (fileType == "cpp"  ||  fileType  == "c")  {
        // 正则表达式匹配函数定义
//        std::regex functionRegex(R"(\b\w+(::\w+)?\s*\w+\s*\([^)]*\)\s*\{)");
//        std::regex functionRegex(R"(\b\w+(::\w+)?\s*\w+\s*\([^)]*\)\s*\{)");
//        std::regex functionRegex(R"(\b(?:int\s+)?(\w+(::\w+)?)\s+([a-zA-Z_]\w*)\s*\([^)]*\)\s*\{)");
        std::regex functionRegex(R"(\b([a-zA-Z_]\w*::)?([a-zA-Z_]\w*)\s*\([^)]*\)\s*\{)");
        // 正则表达式匹配单行注释
        std::regex singleLineCommentRegex(R"(//.*)");
        // 正则表达式匹配多行注释
        std::regex multiLineCommentRegex(R"(/\*.*?\*/)", std::regex::extended);
        // 统计函数数量和名称
        int commentCount = 0;
        std::map<std::string, int> functionCount;  // 用于统计函数数量和名称
        std::smatch match;
        std::string::const_iterator searchStart(s.cbegin());
        while (std::regex_search(searchStart, s.cend(), match, functionRegex)) {
            std::string functionName = match[0].str(); // 获取函数名称
            functionCount[functionName]++;
            searchStart = match.suffix().first;
        }

        // 统计单行注释数量
        searchStart = s.cbegin();
        while (std::regex_search(searchStart, s.cend(), match, singleLineCommentRegex)) {
            commentCount++;
            searchStart = match.suffix().first;
        }

        // 统计多行注释数量
        searchStart = s.cbegin();
        while (std::regex_search(searchStart, s.cend(), match, multiLineCommentRegex)) {
            commentCount++;
            searchStart = match.suffix().first;
        }

        std::set<std::string> cpp = {"asm", "else", "new", "this", "auto", "enum", "operator", "throw", "bool", "explicit", "private", "true", "break", "export", "protected", "try", "case", "extern", "public", "typedef", "catch", "false", "register", "typeid", "char", "float", "reinterpret_cast", "typename", "class", "for", "return", "union", "const", "friend", "short", "unsigned", "const_cast", "goto", "signed", "using", "continue", "if", "sizeof", "virtual", "default", "inline", "static", "void", "delete", "int", "static_cast", "volatile", "do", "long", "struct", "wchar_t", "double", "mutable", "switch", "while", "dynamic_cast", "namespace", "template"};
        for (auto & c : vec) {
            if (cpp.find(c.first) == cpp.end()) continue;
            res += c.first;
            res += "->";
            res += std::to_string(c.second);
            res += '\n';
        }
        // 添加函数统计结果
        res += "\nFunctions:\n";
        for (auto &func : functionCount) {
            res += func.first;
            res += "->";
            res += std::to_string(func.second);
            res += '\n';
        }

        // 添加注释统计结果
        res += "\nComments:\n";
        res += "Total Comments: ";
        res += std::to_string(commentCount);
        res += '\n';
    }  else {
        for (auto & c : vec) {
            res += c.first;
            res += "->";
            res += std::to_string(c.second);
            res += '\n';
        }
    }


    ui->textBrowser->setText(QString::fromStdString(res));
}


void Counter::toClipBoard() {
    QClipboard *clipboard = QApplication::clipboard();

    // 将 QString 放入剪切板
    clipboard->setText(ui->textBrowser->toPlainText());
}
