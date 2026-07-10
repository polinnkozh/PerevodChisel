#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QDebug>
#include <QDialog>
#include <QInputDialog>
#include <QDebug>
#include <QMessageBox>
#include <QRegularExpression>
#include <QFileDialog>
#include <QFile>
#include <vector>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Перевод чисел между системами счисления");
    setButtonsEnabled();
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::setButtonsEnabled()
{
    ui->spinBox->setValue(2);
    ui->spinBox->setMaximum(151);
    ui->spinBox->setMinimum(2);
    ui->spinBox_2->setValue(2);
    ui->spinBox_2->setMaximum(151);
    ui->spinBox_2->setMinimum(2);
    ui->textEdit_2->clear();
    ui->textEdit_2->setFocus();
}
bool periodicDecimalDR = 0;
long long positionFromDecimalDR = 0, amountOfNumsDecimalDR = 0;
QString UNIMPORTANTnulls;
bool OSNDrobnPeriodic = 0;
long long OSNDrobnPositionFrom = 0;
long long amountOfNumsPeriodicDR = 0;
bool periodInDecimal = 0;
void obnul() {
    periodicDecimalDR = 0;
    positionFromDecimalDR = 0;
    amountOfNumsDecimalDR = 0;
    OSNDrobnPeriodic = 0;
    OSNDrobnPositionFrom = 0;
    amountOfNumsPeriodicDR = 0;
    periodInDecimal = 0;
}
QString converterToBigOsn (int num) {
    //std::cout << "here" << std::endl;
    QString ans;
    ans += ']';
    while (num) {
        ans += char((num%10)+48);
        num /= 10;
        //std::cout << ans<<" ans"<<std::endl;
    }
    ans +='[';
    return ans;
}
QString converterDRToBigOsn (int num) {
    //std::cout << "here" << std::endl;
    QString ans;
    ans += ']';
    while (num) {
        ans += char((num%10)+48);
        num /= 10;
        //std::cout << ans<<" ans"<<std::endl;
    }
    ans +='[';
    std::reverse(ans.begin(),ans.end());

    return ans;
}
struct bigInt {
    static const long long BASE = 1e9;
    static const long long SIZE = 100;
    QString ans, drobn;
    std::vector <long long> vec;
    bigInt() {
        for (int i = 0; i < SIZE; i++) {
            vec.push_back(0);
        }
    }
    bigInt(long long x) {
        while (x) {
            vec.push_back(x % BASE);
            x /= BASE;
        }
    }
    bigInt& operator=(const bigInt& other) {
        this->vec.clear();
        for (long long u:other.vec) {
            this->vec.push_back(u);
        }
        return *this;
    }
    void operator+=(const bigInt& other) {
        int carry = 0;
        for (size_t i=0; i<std::max(this->vec.size(),other.vec.size()) || carry; ++i) {
            if (i == this->vec.size()) {
                this->vec.push_back (0);
            }
            this->vec[i] += carry + (i < other.vec.size() ? other.vec[i] : 0);
            carry = this->vec[i] >= BASE;
            if (carry)  this->vec[i] -= BASE;
        }
    }

    void operator-=(const bigInt& other) {
        int carry = 0;
        for (size_t i=0; i<other.vec.size() || carry; ++i) {
            this->vec[i] -= carry + (i < other.vec.size() ? other.vec[i] : 0);
            carry = this->vec[i] < 0;
            if (carry)  this->vec[i] += BASE;
        }
        while (this->vec.size() > 1 && this->vec.back() == 0) {
            this->vec.pop_back();
        }
    }
    void operator*=(const long long b) {
        int carry = 0;
        for (size_t i=0; i<this->vec.size() || carry; ++i) {
            if (i == this->vec.size())
                this->vec.push_back (0);
            long long cur = carry + this->vec[i] * 1ll * b;
            this->vec[i] = int (cur % BASE);
            carry = int (cur / BASE);
        }
        while (this->vec.size() > 1 && this->vec.back() == 0) {
            this->vec.pop_back();
        }
    }
    int cmp(const bigInt &that) const {
        if (vec.size() != that.vec.size())
            return vec.size() < that.vec.size() ? -1 : 1;
        for (int i = vec.size() - 1; i >= 0; i--) {
            if (vec[i] != that.vec[i])
                return vec[i] < that.vec[i] ? -1 : 1;
        }
        return 0;
    }
    void operator*=(const bigInt other) {
        bigInt ans;
        ans.vec.resize(vec.size() + other.vec.size() + 1);
        for (int i = 0; i < vec.size(); i++) {
            for (int j = 0, carry = 0; j < other.vec.size() || carry; j++) {
                long long cur = ans.vec[i+j] + vec[i] * 1ll * (j < (int)other.vec.size() ? other.vec[j] : 0) + carry;
                //std::cout << ans.vec[i+j] << " " << vec[i] << std::endl;
                //std::cout << cur << std::endl;
                ans.vec[i+j] = int (cur % BASE);
                carry = int (cur / BASE);
            }
        }
        while (ans.vec.size() > 1 && ans.vec.back() == 0)
            ans.vec.pop_back();
        *this = ans;
    }
    void operator/=(const long long b) {
        int carry = 0;
        for (int i=(int)this->vec.size()-1; i>=0; --i) {
            long long cur = this->vec[i] + carry * 1ll * BASE;
            this->vec[i] = int (cur / b);
            carry = int (cur % b);
        }
        while (this->vec.size() > 1 && this->vec.back() == 0) {
            this->vec.pop_back();
        }
        if (carry <= 9) {
            ans += char(carry+48);
            //std::cout << carry << " " << char(carry+48) << std::endl;
        } else if (carry >= 10 && carry <=28){
            //std::cout << carry << " " << char(carry + 55)<<std::endl;
            ans += char(carry + 55);
        } else {
            ans += converterToBigOsn(carry);
        }
        //std::cout <<"here"<< ans<< " " << carry;
    }
    void operator/=(const bigInt other) {
        bigInt ans, carry;
        ans.vec.resize(vec.size() + other.vec.size() + 1);
        for (int i = vec.size() - 1; i >= 0; i--) {
            carry *= BASE;
            carry.vec[0] = vec[i];
            int l = 0, r = BASE - 1, m;
            while (l + 1 < r) {
                m = l + (r - l) / 2;
                bigInt that = other;
                that *= m;
                if (that.cmp(carry) <= 0)
                    l = m;
                else
                    r = m;
            }
            bigInt that = other;
            bigInt that2 = that;
            that *= r;
            that2 *= ans.vec[i];
            ans.vec[i] = that.cmp(carry) <= 0 ? r : l;
            carry -= that2;
        }
        while (ans.vec.size() > 1 && ans.vec.back() == 0)
            ans.vec.pop_back();
        *this = ans;
    }
    friend std::ostream& operator<<(std::ostream& out, const bigInt& a) {
        for (long long i = a.vec.size()-1; i >= 0; --i) {
            out << a.vec[i];
        }
        return out;
    }
};
QString toStr (bigInt num) {
    // std::cout << "here" << std::endl;
    //std::cout << num << std::endl;
    int carry = 0, b = 10;
    QString ans;
    //std::cout << num.vec.size() << " " << num.vec[0] << std::endl;
    while (num.vec.size() > 0 && !(num.vec[0] == 0 && num.vec.size() == 1)) {
        long long x = num.vec[num.vec.size()-1];
        QString ans1;
        while (x) {
            ans1 += char((x%10)+48);
            x/=10;
        }
        std::reverse(ans1.begin(),ans1.end());
        ans += ans1;
        num.vec.pop_back();
    }
    //std::cout << "ans" << std::endl;
    //std::cout << ans << std::endl;
    //std::cout << "end" << std::endl;
    return ans;
}
int check(QString& s, long long osn) {
    bool onlynulls = 1;
    bool sko = 0, skz = 0;
    bool ended = 0, dr = 0;
    int number = 0;
    bool skvadrO = 0, skvardZ = 0;
    for (long long i = 0; i < s.size(); ++i) {
        //std::cout << s[i] << std::endl;
        if (s[i] != '.' && s[i] != '(' && s[i] != ')' && s[i] != '0') onlynulls = 0;
        if (s[i] == '[') {
            if (skvadrO) ended = 1;
            else skvadrO = 1;
        } else if (s[i] == ']') {
            if (skvadrO && !skvardZ) {
                skvadrO = 0;
                //std::cout <<number << std::endl;
                if (number >= osn) ended = 1;
                number = 0;
            } else {
                ended = 1;
            }
        } else if (s[i] == '.') {
            if (dr == 0) {
                dr = 1;
            } else {
                ended = 1;
            }
        }else if (s[i] >= 'A' && s[i] <= 'Z') {
            if (s[i].unicode() - 55 >= osn) {
                ended = 1;
            }
        } else if (s[i] >= '0' && s[i] <= '9'){
            if (s[i].unicode()-int('0') >= osn) ended = 1;
            if (skvadrO) {
                number *= 10;
                number += s[i].unicode()-int('0');
            }
        } else if (s[i] == '(') {
            if (!sko && dr) {
                sko = 1;
            } else ended = 1;
        } else if (s[i] == ')') {
            if (sko && !skz) skz = 1;
            else ended = 1;
        } else {
            ended = 1;
        }
        if (ended) {
            return 0;
        }
    }
    //std::cout << ended;
    if (sko && skz) {
        return 3;
    } else if (sko && !skz) return 0;
    if (dr) {
        if (onlynulls) return 5;
        return 2;
    }
    if (ended)
        return 1;
    if (onlynulls) return 5;
    return 1;
}
std::pair <int,long long> sch (QString& s, long long indx) {
    int number = 0;
    long long indx2 = 0;
    for (long long i = indx + 1; i <= s.size(); ++i) {
        if (s[i] == ']') {
            indx2 = i + 1;
            break;
        }
        number *= 10;
        number += s[i].unicode() - int('0');
    }
    return std::make_pair(number,indx2 - 1);
}
bigInt read (QString& s, long long osn) {
    bigInt num(0);
    for (long long i = 0; i < s.size(); ++i) {
        //std::cout << s[i] << " " << num << std::endl;
        if (s[i] == '.') {
            return num;
        }
        bigInt x(0);
        if (s[i] == '[') {
            std::pair <int, long long> a = sch(s,i);
            i = a.second;
            x = a.first;
            //std::cout << i << " " << x << std::endl;
        }else if (s[i] >= 'A' && s[i] <= 'Z') {
            x = s[i].unicode() - 55;
        } else {
            x = s[i].unicode()-int('0');
        }
        //std::cout << x << std::endl;
        num *= osn;
        num += x;
    }
    //std::cout << "num " << num << std::endl;
    return num;
}
QString convert (bigInt num, long long osn) {
    while (num.vec.size() > 1 || num.vec.size() > 0) {
        if (num.vec[0] <= 0) break;
        //std::cout << num.vec.size() << std::endl;
        num /= osn;
    }
    std::reverse(num.ans.begin(),num.ans.end());
    //std::cout << "this " << num.ans << std::endl;
    return num.ans;
}

//drobi
//DecimalDR
bigInt DRtoDecimal (QString& s, long long osn) {
    //periodicDecimalDR = 0;
    //positionFromDecimalDR = 0;
    std::map <QString,bool> used;
    std::map <QString,long long> from;
    bigInt num(0);
    //unsigned long long st = 1;
    bigInt st(1);
    bool tochka = 0;
    for (long long i = 0; i <s.size(); ++i) {
        if (s[i] == '(') break;
        if (tochka) {
            bigInt x(0);
            if (s[i] == '[') {
                std::pair <int, long long> a = sch(s,i);
                i = a.second;
                x = a.first;
            } else if (s[i] >= 'A' && s[i] <= 'Z') {
                x = s[i].unicode() - 55;
            } else {
                //std::cout << s[i] << " " <<s[i].unicode() << " " <<int('0')<<std::endl;
                x = s[i].unicode()-int('0');
            }
            //std::cout << num << " " << x << " " << osn<< std::endl;
            num *= osn;
            if (x.vec.size() !=0) {
                num += x;
            }
            st *= osn;
        }
        if (s[i] == '.') {
            tochka = 1;
        }
    }
    //std::cout << num <<" num"<< std::endl;
    bigInt ans(0);

    long long iter = 1000;
    while (iter && num.vec.size() > 0) {
        if (num.vec[0] <= 0) break;
        --iter;
        num *= 10;
        bigInt num1 = num;
        num1 /= st;
        if ((ans.vec.size() == 0 || ans.vec[0] == 0) && num1.vec[0] == 0) {
            UNIMPORTANTnulls+='0';
        }
        amountOfNumsDecimalDR++;
        ans *= 10;
        ans += num1;
        num1 *= st;
        num -= num1;
        QString s = toStr(num);
        if (used[s]) {
            periodInDecimal = 1000-iter;
            //std::cout << "here " << s<<std::endl;
            ans /= 10;
            amountOfNumsDecimalDR--;
            //positionFromDecimalDR = from[s];
            //periodicDecimalDR = 1;
            break;
        }
        used[s] = 1;
        from[s] = 1000 - iter;
    }

    return ans;
}

QString DRfromDecimal (bigInt num, long long osn) {
    //std::cout << "num " << num << std::endl;
    OSNDrobnPeriodic = 0;
    OSNDrobnPositionFrom = 0;
    std::map <QString,bool> used;
    std::map <QString,long long> from;
    QString ans;
    long long iter = 1000;
    long long it = 0;
    //std::cout << num <<" num"<< std::endl;
    while (num.vec.size() > 0 && iter) {
        //std::cout << num <<" num"<< std::endl;
        if (num.vec[0] <= 0 && num.vec.size() == 1) break;
        --iter;
        ++it;
        num *= osn;
        long long siz = num.vec.size() - 1;
        siz *= 9;
        long long h = num.vec[num.vec.size() - 1];
        while (h) {
            h /= 10;
            ++siz;
        }
        int answ = 0;
        //std::cout << num << " secondo" << std::endl;
        while (siz > amountOfNumsDecimalDR) {
            --siz;
            int x = num.vec[num.vec.size()-1];
            int sizeOfX = 1;
            int des = 1;
            while (x > 9) {
                sizeOfX++;
                x/=10;
                des *=10;
            }
            answ *= 10;
            answ += x;
            x *= des;
            // std::cout << x<<" "<<num.vec[num.vec.size()-1] << std::endl;
            num.vec[num.vec.size()-1] -= x;
            int x1 = num.vec[num.vec.size()-1];
            int sizeOfX1 = 0;
            while (x1) {
                x1 /= 10;
                sizeOfX1++;
            }
            siz -= (sizeOfX - sizeOfX1 - 1);
            while (num.vec.size() > 1 && num.vec.back() == 0) {
                num.vec.pop_back();
            }
        }
        //std::cout <<"here" << std::endl;
        //std::cout << answ <<" answ"<< std::endl;
        if (answ <= 9) {
            ans += char(answ+48);
            //std::cout << carry << " " << char(carry+48) << std::endl;
        } else if (answ >= 10 && answ <=28){
            //std::cout << carry << " " << char(carry + 55)<<std::endl;
            ans += char(answ + 55);
        } else {
            // std::cout << "ans " << answ << std::endl;
            ans += converterDRToBigOsn(answ);
        }
        QString s = toStr(num);
        //std::cout << std::endl<<s << std::endl;
        //std::cout << "this " << num <<std::endl<< " s " << s <<" ended"<< std::endl;
        //std::cout << "s " <<std::endl<< s << std::endl;
        //std::cout << "used[s] " << used[s] << std::endl;
        if (used[s]) {
            //std::cout << "this" << std::endl;
            //ans[ans.size() - 1] = ' ';
            amountOfNumsDecimalDR--;
            OSNDrobnPositionFrom = from[s];
            OSNDrobnPeriodic = 1;
            break;
        }
        used[s] = 1;
        from[s] = 1000 - iter;
        //std::cout << "num1 " << num << " " << num.vec.size() << std::endl;
    }
    return ans;
}
long long toSt  (long long x, long long st) {
    if (st == 0) return 1;
    if (st%2 == 0) {
        long long d = toSt(x,st/2);
        return d * d;
    } else {
        return x * toSt(x,st-1);
    }
}
bigInt PERIODICtoDecimal (QString& s, long long osn, bigInt& firstt) {
    bool opened = 0;
    bool tochka = 0;
    long long predper = 0, dlper = 0;
    bigInt num(0);
    for (long long i = 0; i <s.size(); ++i) {
        if (opened && s[i] != ')') {
            dlper++;
            bigInt x(0);
            if (s[i] == '[') {
                std::pair <int, long long> a = sch(s,i);
                i = a.second;
                x = a.first;
            } if (s[i] >= 'A' && s[i] <= 'Z') {
                x = s[i].unicode() - 55;
            } else {
                x = s[i].unicode()-int('0');
            }
            num *= osn;
            num += x;
        } else if (tochka && s[i] != ')' && s[i] != '(') predper++;
        if (s[i] == '(') opened = 1;
        if (s[i] == '.') tochka = 1;
    }
    std::map <QString,bool> used;
    std::map <QString,long long> from;
    bigInt st(1);
    bigInt helpful(1);
    for (long long i = 0; i < predper; ++i) {
        st *= osn;
    }
    //std::cout << predper<< " " <<dlper << std::endl;
    //std::cout << st<<std::endl;
    for (long long i = 0; i < dlper; ++i) {
        helpful *= osn;
    }
    //std::cout << helpful<<std::endl;
    helpful -= 1;
    st *= helpful;
    //long long st = toSt(osn,predper) * (toSt(osn,dlper) -1);
    // std::cout << num << " " << st<<std::endl;
    //std::cout << num << " " << dlper << " " << st << std::endl;
    bigInt ans(0);
    long long iter = 1000;
    while (iter && num.vec[0] > 0) {
        //std::cout << num << " num" << std::endl;
        amountOfNumsPeriodicDR++;
        --iter;
        num *= 10;
        bigInt num1 = num;
        num1 /= st;
        //ans+=num1
        //std::cout << num1 << std::endl;
        if ((ans.vec.size() == 0 || ans.vec[0] == 0) && num1.vec[0] == 0) {
            UNIMPORTANTnulls+='0';
            //amountOfNull++;
        }
        //amountOfNumsDecimalDR++;
        ans *= 10;
        //std::cout << num1 << " this " << 10 << std::endl;
        //ans += num1;
        if (num1.vec[0] >=10) {
            // std::cout << "here" << std::endl;
            bigInt y = num1;
            y -= 10;
            ans += y;
            firstt += 1;
        } else {
            ans += num1;
        }
        //std::cout << num1<<std::endl;
        num1 *= st;
        num -= num1;
        QString s = toStr(num);
        if (used[s]) {
            //std::cout << "this" << std::endl;
            ans /= 10;
            amountOfNumsPeriodicDR--;
            positionFromDecimalDR = from[s];
            periodicDecimalDR = 1;
            break;
        }
        used[s] = 1;
        from[s] = 1000 - iter;
    }

    return ans;
}
void MainWindow::on_pushButton_clicked()
{
    obnul();
    if (!ui->textEdit_2->toPlainText().length())
    {
        QMessageBox::warning(this, "Ошибка!", "Введите число!");
        ui->textEdit_2->setFocus();
        return;
    }
    QString line;
    int n,m;
    line = ui->textEdit_2->toPlainText();
    n = ui->spinBox->value();
    m = ui->spinBox_2->value();
    int checking = check(line,n);
    if (!check(line,n)) {
        QMessageBox::warning(this, "Ошибка!", "Число некорректно!");
        ui->textEdit_2->setFocus();
        return;
    }
    if (n == m) {
        ui->textEdit->clear();
        ui->textEdit->append(line);
        return;
    }
    if (checking == 5) {
        ui->textEdit->clear();
        ui->textEdit->append(0);
    } if (checking == 1) {
        bigInt num = read(line,n);
        QString ans = convert(num,m);
        ui->textEdit->clear();
        ui->textEdit->append(ans);
    } else if (checking == 2) {
        bigInt num = read(line,n);
        bigInt den = DRtoDecimal(line,n);
        QString ans = convert(num,m);
        if (ans.size() == 0) ans = "0";
        QString ans2 = DRfromDecimal(den, m);
        if (m == 10 && periodInDecimal) {
            ui->textEdit->clear();
            //ui->textEdit->append(ans);
            QString ans3 = ans;
            ans3+='.';
            long long i = 0;
            while (i + 1 < periodInDecimal) {
                ans3 += ans2[i];
                ++i;
            }
            ans3 += '(';
            while (i < ans2.size()) {
                ans3 += ans2[i];
                ++i;
            }
            ans3 += ')';
            ui->textEdit->append(ans3);
        } else {
        if (!OSNDrobnPeriodic) {
            ans += '.';
            ans += ans2;
            ui->textEdit->clear();
            ui->textEdit->append(ans);
            //std::cout <<std::endl<< ans <<"." << ans2;
        } else {
            QString ans1 = ans;
            ans1 += '.';
            for (long long i = 0; i < OSNDrobnPositionFrom; ++i) {
                ans1 += ans2[i];
            }
            ans1 += '(';
            for (long long i = OSNDrobnPositionFrom; i < ans2.size(); ++i) {
                ans1 += ans2[i];

            }
            ans1 += ')';
            ui->textEdit->clear();
            ui->textEdit->append(ans1);
        }
        }
    } else if (checking == 3) {
        bigInt num = read(line,n);
        bigInt den = DRtoDecimal(line,n);
        //forMe();
        //den += PERIODICtoDecimal(line,n);
        bigInt ddd = PERIODICtoDecimal(line,n,num);
        while (den.cmp(ddd) > 0 && (den.vec.size() > 0) && (ddd.vec.size() > 0)) {
            //std::cout << den << " " << ddd << std::endl;
            ddd *= 10;
        }
        while (ddd.cmp(den) > 0 && (den.vec.size() > 0) && (ddd.vec.size() > 0)) {
            den *= 10;
        }
        den += ddd;
        amountOfNumsDecimalDR = std::max(amountOfNumsPeriodicDR, amountOfNumsDecimalDR);
        //forMe();
        //std::cout << num << "." <<UNIMPORTANTnulls<< den<< std::endl;
        QString ans = convert(num,m);
        if (ans.size() == 0) ans = "0";
        QString ans2 = DRfromDecimal(den, m);
        if (ans2.size() == 0) ans2 = "0";
        if (m == 10 && periodInDecimal) {
            ui->textEdit->clear();
            //ui->textEdit->append(ans);
            QString ans3 = ans;
            long long i = 0;
            while (i + 1 < periodInDecimal) {
                ans3 += ans2[i];
                ++i;
            }
            ans3 += '(';
            while (i < ans2.size()) {
                ans3 += ans2[i];
                ++i;
            }
            ans3 += ')';
            ui->textEdit->append(ans3);
        } else {
        if (!OSNDrobnPeriodic) {
            ans += '.';
            ans += ans2;
            ui->textEdit->clear();
            ui->textEdit->append(ans);
        } else {
            QString ans1 = ans;
            ans1 += '.';
            for (long long i = 0; i < OSNDrobnPositionFrom; ++i) {
                ans1 += ans2[i];
            }
            ans1 += '(';
            for (long long i = OSNDrobnPositionFrom; i < ans2.size(); ++i) {
                ans1 += ans2[i];

            }
            ans1 += ')';
            ui->textEdit->clear();
            ui->textEdit->append(ans1);
        }
        }
    }
}


void MainWindow::on_actionsave_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить файл как...", "", "Текстовый файл (*.txt)");
    if (!fileName.length()) {
        return;
    }
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Ошибка!", "Файл недоступен для записи!");
        return;
    }

    //file.write(ui->TE_Output->toPlainText().toUtf8());
    QString str = ui->textEdit->toPlainText();
    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    /*for (unsigned int i = 0; i < amount; i++) {
        stream << (*strs[i]) + "\r\n";
    }*/
    stream << str;
    file.close();
}


void MainWindow::on_actionopen_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть файл", "", "Текстовый файл (*.txt)");
    if (!fileName.length()) {
        return;
    }
    QFile file(fileName);
    if (!file.exists()) {
        QMessageBox::warning(this, "Ошибка!", "Файл не найден!");
        return;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Ошибка!", "Файл недоступен для чтения!");
        return;
    }
    QString line = file.readLine();
    ui->textEdit_2->clear();
    ui->textEdit_2->append(line);
    file.close();

}

