#include <QApplication>
#include <QComboBox>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>


//backwindow class enq stexcum
class BankWindow final : public QMainWindow {
public:
    BankWindow() {
        //patuhani anunn e poxum ev verapoxum e nra chapery
        setWindowTitle("Bank Management System");
        resize(1050, 700);
        //steghcum enq tab control (new-ov dynamic hishoxutyun enq hatkacnum isk this-ov darcnum cnox)
        auto *tabs = new QTabWidget(this);
        //stexcum enq customers tab
        tabs->addTab(customerPage(), "Customers");
        //stexcum enq accounts tab
        tabs->addTab(accountPage(), "Accounts");
        //stexcum enq transactions tab
        tabs->addTab(transactionPage(), "Transactions"); 
        //bolor tab-ery texadrum enq patuhani mej
        setCentralWidget(tabs); 
        //informacian stanum enq sql-ic
        refreshAll();
    }
private:
    //stexcum enq hxumner textayin dashteri hamar
    QLineEdit *name{}, *phone{}, *email{}, *address{}; 

    //stexcum enq dropdown cucakner
    QComboBox *customerBox{}, *accountBox{}, *type{}; 

    //gumari nermucman tox
    QDoubleSpinBox *amount{};

    //pahum e GUI-i axyusaknery
    QTableWidget *customerTable{}, *accountTable{}, *transactionTable{};

    //stexcum enq axyusak stexcox funkcia
    static QTableWidget *makeTable(const QStringList &headers) { 
        //nor axyusak enq stexcum
        auto *t = new QTableWidget; 
        //talis and syuneri qanaky
        t->setColumnCount(headers.size());
        //syunerin anunner enq talis
        t->setHorizontalHeaderLabels(headers);
        //hnaravorutyun e talis dashteri chapery nuyny pahel nuynisk mecacnel ev poqracneilis
        t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        //ogtatirojy chi toxnum popoxel bjijnery
        t->setEditTriggers(QAbstractItemView::NoEditTriggers); 
        //ynterlis yntrvum e amboxj toxy voch te mek bjij
        t->setSelectionBehavior(QAbstractItemView::SelectRows); 
        //veradarcnum enq patrasti axyusaky
        return t;
    }

    //stexcum ev veradarcnum e customer tab-y
    QWidget *customerPage() {
        //stexcum e wigdet vori mej linelu en mnacac tarrery
        auto *p = new QWidget; 
        //ejin uxxahayac dasavorutyun enq talis 
        auto *l = new QVBoxLayout(p);
        //dasavorum e 
        auto *f = new QFormLayout; 

        //text-i dashter e stexcum
        name=new QLineEdit; 
        phone=new QLineEdit; 
        email=new QLineEdit; 
        address=new QLineEdit; 

        //avelacnum e dashter ev irenc anunnery
        f->addRow("Full name:",name); 
        f->addRow("Phone:",phone); 
        f->addRow("Email:",email); 
        f->addRow("Address:",address); 

        //uxxahayac dasavorum
        l->addLayout(f); 

        //stexcum e add customer kochak
        auto *b=new QPushButton("Add Customer");
        //eji vra texadrum e kochaky
        l->addWidget(b); 
        //stexcum e axyusaky irenc anunnerov
        customerTable=makeTable({"ID","Full name","Phone","Email","Address"}); 
        //eji vra avelacnum e axyusaky
        l->addWidget(customerTable); 
        //kochaky kapum e addcustomer funkciayi het
        connect(b,&QPushButton::clicked,this,[this]{addCustomer();}); 
        //veradarcnum e customer ejy
        return p; 
    }

    //funkcia vory stexcum e accounts tab-y
    QWidget *accountPage() { 
        //stexcum enq wigdet vori mej linelu en mnacac tarrery
        auto *p=new QWidget;
        //ejin uxxahayac dasavorutyun enq talis 
        auto *l=new QVBoxLayout(p); 
        //dasavorum e 
        auto *f=new QFormLayout; 

        //customerneri dropdown cucak e stexcum
        customerBox=new QComboBox; 

        //form-i mej e avelacum ayd cucaky
        f->addRow("Customer:",customerBox);

        //uxxahayac dasavorutyun e talis
        l->addLayout(f); 

        //stexcum e kochak vory bacum e saving account
        auto *b=new QPushButton("Open Savings Account");
        
        //form-um avelacnum enq ayd kochaky
        l->addWidget(b); 

        //stexcnum enq akauntneri axyusak
        accountTable=makeTable({"ID","Account number","Customer","Type","Balance"}); 

        //form-um avelacnum enq ayd axyusaky
        l->addWidget(accountTable); 

        //kochaky kapum enq openaccount funkiayi het
        connect(b,&QPushButton::clicked,this,[this]{openAccount();}); 
        
        //veradarcnum enq customer ejy
        return p; 
    }

    //stexcum enq transactions tab
    QWidget *transactionPage() { 
        //stexcum enq wigdet vori mej linelu en mnacac tarrery
        auto *p=new QWidget; 

        //erji uxxahayac dasavorutyn
        auto *l=new QVBoxLayout(p); 

        //dasavorum e 
        auto *f=new QFormLayout;
        
        //dropdown e stexcum bankayin akauntneric
        accountBox=new QComboBox; 

        //transactionneri tesaki dropdown enq stexcum
        type=new QComboBox; 

        //type-ic talis enq deposit ev withdrawal tesakner
        type->addItems({"Deposit","Withdrawal"}); 

        //gumari nermucman hamar 
        amount=new QDoubleSpinBox; 

        //min-max gumari arjeqner
        amount->setRange(.01,100000000); 

        //tuyl talis nermucel voch amboxj tver
        amount->setDecimals(2); 

        //dolari nshann e avelacnum 
        amount->setPrefix("$ "); 

        //avelacnum enq dashter irenc anunnerov
        f->addRow("Account:",accountBox); 
        f->addRow("Operation:",type); 
        f->addRow("Amount:",amount); 

        //dasavorum enq 
        l->addLayout(f);
        
        //stexcum enq process transaction kochak
        auto *b=new QPushButton("Process Transaction"); 

        //texadrum enq kochaky eji vra
        l->addWidget(b);

        //transaction axyusak enq stexcum
        transactionTable=makeTable({"ID","Account","Type","Amount","Date","Description"}); 

        //texadrum enq eji vra
        l->addWidget(transactionTable); 

        //kochaky kapum enq processtransaction funkciayi het
        connect(b,&QPushButton::clicked,this,[this]{processTransaction();}); 
        //veradarcnum enq ejy
        return p; 
    }

    //funkcia vory ognum e ashxatecnel SQL-y
    bool run(QSqlQuery &q) { 
        //ete xndir chi linum ashxatanqi jamanak veradarcnum e true
        if(q.exec()) 
            return true; 
        //ete inch vor sxal ka veradarcnum e ayn
        QMessageBox::critical(this,"Database error",q.lastError().text()); 
            return false; 
    }


    void addCustomer() { 
        //stugum e vor name dashty datark lini
        if(name->text().trimmed().isEmpty()){
            //ete datark e cuyc e talis zgushacum
            QMessageBox::warning(this,"Missing name","Enter the customer's name.");
            return;
        } 
        //SQL query obyekt enq stexcum
        QSqlQuery q;

        //patrastum enq insert hramany
        q.prepare("INSERT INTO customers(full_name,phone,email,address) VALUES(?,?,?,?)");

        //kanchum ev avelacnum enq dashtery
        q.addBindValue(name->text());
        q.addBindValue(phone->text());
        q.addBindValue(email->text());
        q.addBindValue(address->text()); 

        //ashxatecnum enq ev verjum datarkum dashtery
        if(run(q)){
            name->clear();
            phone->clear();
            email->clear();
            address->clear();
            refreshAll();
        }
    }

    
    void openAccount() { 
        //stugum e vor customer-y nshvac lini
        if(customerBox->currentData().isNull()){
            //ete customer chka zgushacnum e vor petq e avelacnel nran
            QMessageBox::warning(this,"No customer","Add a customer first.");
            return;
        } 
        
        //sql suery obyekt
        QSqlQuery q; 
        //saving acciunt e stexcum ev kapum customerin
        q.prepare("INSERT INTO accounts(customer_id,account_number,account_type) VALUES(?,?, 'Savings')"); 

        //database-i id-in stanum
        q.addBindValue(customerBox->currentData()); 

        //milivayrkyannerov avelacnum e nerka jamanaky
        q.addBindValue(QString("AC%1").arg(QDateTime::currentMSecsSinceEpoch())); 

        //ashxatacnum enq ev refresh anum vorpeszi toxy avelana ev ereva
        if(run(q))
            refreshAll(); 
    }


    void processTransaction() { 
        //stugum enq vor akaunt nshvac lini
        if(accountBox->currentData().isNull()){
            QMessageBox::warning(this,"No account","Open an account first.");
            return;
        } 
        //yntrum enq akaunti id-in
        int id=accountBox->currentData().toInt(); 

        //useri mutqagrac gumarn e stanum
        double value=amount->value(); 

        //ete pahpanvac operacian deposit e apa veradarcnum e true
        bool deposit=type->currentText()=="Deposit"; 

        //sksum e transaction
        QSqlDatabase::database().transaction(); 


        QSqlQuery bal; 
        //stanum e nerka balansy ev jamanakavorapes toxy darcnum anhasaneli
        bal.prepare("SELECT balance FROM accounts WHERE account_id=? FOR UPDATE"); 
        bal.addBindValue(id); 
        //stugum enq vor SQL harcumy katarvac lini
        if(!run(bal)||!bal.next()){
            QSqlDatabase::database().rollback();
            return;
        } 
        //ete durs bervox gumary aveli mec e qan customer-i balancin ka, apa chexarkvum e 
        if(!deposit&&bal.value(0).toDouble()<value){
            QSqlDatabase::database().rollback();
            QMessageBox::warning(this,"Insufficient funds","Withdrawal exceeds the account balance.");
            return;
        } 

        //sql harcum enq patrastum
        QSqlQuery up; 
        //avelacnum enq gumar depositi hamar
        up.prepare(QString("UPDATE accounts SET balance=balance %1 ? WHERE account_id=?").arg(deposit?"+":"-"));
        up.addBindValue(value);
        up.addBindValue(id); 

        //sql harcum
        QSqlQuery rec;

        //grancum e depositi kam withadral-i patmutyuny
        rec.prepare("INSERT INTO transactions(account_id,transaction_type,amount,description) VALUES(?,?,?,?)");
        rec.addBindValue(id);
        rec.addBindValue(type->currentText());
        rec.addBindValue(value);
        rec.addBindValue("Processed in desktop application"); 

        //stugum e ete naxord gorcoxutyunnery katarvac chen zgushacum e anum
        if(!run(up)||!run(rec)){
            QSqlDatabase::database().rollback();
            return;
        } 
        //pahpanum e tvyalneri bazayi bolor popoxutyunnery
        QSqlDatabase::database().commit();
        refreshAll();

        //cuyc e talis vor hajoxutyamb katarvel en gorcoxutyunnery
        QMessageBox::information(this,"Success",type->currentText()+" completed successfully."); 
    }

    void loadCustomers(){
        QSqlQuery q("SELECT customer_id,full_name,phone,email,address FROM customers ORDER BY customer_id DESC");
        customerTable->setRowCount(0);customerBox->clear();
        int r=0;
        while(q.next()){customerTable->insertRow(r);
            for(int c=0;c<5;c++)customerTable->setItem(r,c,new QTableWidgetItem(q.value(c).toString()));
                customerBox->addItem(q.value(1).toString(),q.value(0));
                r++;}
    }

    //funkcia vory kardum informacian ev cuyc e talis axyusakneri tesqov
    void loadAccounts(){
        //informacia enq vercnum accountneric eb customerneric
        QSqlQuery q("SELECT a.account_id,a.account_number,c.full_name,a.account_type,a.balance FROM accounts a JOIN customers c ON c.customer_id=a.customer_id ORDER BY a.account_id DESC");
        //jnjum e naxord toxery minchev nor tvyal nermucely
        accountTable->setRowCount(0);
        accountBox->clear();
        int r=0;
        //ancnum enq bolor tvyalneri vrayov
        while(q.next()){
            accountTable->insertRow(r);
            for(int c=0;c<5;c++)accountTable->setItem(r,c,new QTableWidgetItem(q.value(c).toString()));
            accountBox->addItem(q.value(1).toString()+" - "+q.value(2).toString(),q.value(0));
            r++;
        }
    }

    // kardum e transactionneri tvyalnery ev nerkayacnum axyusakum
    void loadTransactions(){
        //informacia enq vercnum transactionneric
        QSqlQuery q("SELECT t.transaction_id,a.account_number,t.transaction_type,t.amount,t.transaction_time,t.description FROM transactions t JOIN accounts a ON a.account_id=t.account_id ORDER BY t.transaction_id DESC");
        //jnjum e naxord toxery minchev nor tvyal nermucely
        transactionTable->setRowCount(0);
        int r=0;
        //ancnum enq bolor tvyalneri vrayov
        while(q.next()){
            transactionTable->insertRow(r);
            for(int c=0;c<6;c++)transactionTable->setItem(r,c,new QTableWidgetItem(q.value(c).toString()));
            r++;
        }
    }

    //funkcia vory refresh e anum(tarmacnum e) axyusaknery ev dropdawnnnery
    void refreshAll(){
        loadCustomers();
        loadAccounts();
        loadTransactions();
    }
};


int main(int argc,char *argv[]){
    // stexcum enq QT obyekt
    QApplication app(argc,argv);

    //miacnum enq tvyalneri bazan 
    QSqlDatabase db=QSqlDatabase::addDatabase("QMYSQL");
    //konkret im hamakargchi het miacum
    db.setHostName("127.0.0.1");db.setPort(3306);
    //yntrum enq tvyalneeri bazan
    db.setDatabaseName("bank_management");
    //ogtagorcum enq mysql-i armatayin akaunt datark gaxtnabarov
    db.setUserName("root");
    db.setPassword("");
    //bacum enq tvyalneri bazan ete miacumy chi stacvum apa dadarecvum e
    if(!db.open()){
        QMessageBox::critical(nullptr,"Database connection failed",db.lastError().text());
        return 1;
    }

    //stexcum enq patuhan
    BankWindow w;
    //cuyc enq talis patuhany
    w.show();
    //QT-i cikl enq sksum
    return app.exec();
}

/*cd "/Users/ashotandreasyan/Documents/Codex/2026-12-04/c"
 mysql -u root < schema.sql
*/ 
/*cmake --build build
./build/BankManagementSystem*/
