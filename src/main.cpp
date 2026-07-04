#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;
class User
{

protected:
    string fullname;
    User(string n) : fullname(n) {}

public:
    virtual void showinfo() = 0;
    string name()
    {
        return fullname;
    }
};
class Admin : public User
{
private:
    string password;

public:
    Admin(string name, string pass) : User(name), password(pass) {};
    void showinfo() override
    {
        cout << "Username :" << fullname << endl;
        cout << "Password : " << password << endl;
    }
    bool login(string n, string p)
    {
        if (n == fullname && p == password)
        {
            cout << "\n[+] Login Successful. Welcome Admin!\n";
            return true;
        }
        else
        {
            cout << "\n[-] Invalid Username or Password!\n";
            return false;
        }
    }
    string pass()
    {
        return password;
    }
};
class Customer : public User
{

private:
    string phonenumber;

public:
    Customer(string name, string phone) : User(name), phonenumber(phone) {}
    void showinfo() override
    {
        cout << "Custumer :" << fullname << endl;
        cout << "Phone : " << phonenumber << endl;
        cout << "---------------------------\n";
    }
    string namecustomer()
    {
        return fullname;
    }
    string phonenum()
    {
        return phonenumber;
    }
};
class Seat
{
private:
    int seatnumber;
    int status;

public:
    Seat(int num, int sta = 0) : seatnumber(num), status(sta) {}
    void changstatus(int s)
    {
        if (s == 0)
        {
            status = 0;
        }
        else if (s == 1)
        {
            status = 1;
        }
    }
    int statusSeat()
    {
        return status;
    }
};
class Hall
{
private:
    vector<Seat> listseats;
    string typeHall;
    int numberHall;
    // enum type { VIP = 20 }
    void Craetseat()
    {
        if (typeHall == "VIP")
        {
            for (int i = 1; i <= 20; i++)
            {
                Seat newseat(i);
                listseats.push_back(newseat);
            }
        }
        else if (typeHall == "3D")
        {
            for (int i = 1; i <= 10; i++)
            {
                Seat newseat(i);
                listseats.push_back(newseat);
            }
        }
        else if (typeHall == "Normal")
        {
            for (int i = 1; i <= 40; i++)
            {
                Seat newseat(i);
                listseats.push_back(newseat);
            }
        }
        else
        {
            cout << "Wrong!";
        }
    }

public:
    Hall(int numh, string typeh) : numberHall(numh), typeHall(typeh) { Craetseat(); };
    // virtual int ticketPrice() = 0;
    int capacityHall()
    {
        return listseats.size();
    }
    int price()
    {
        if (typeHall == "VIP")
        {
            return 50;
        }

        else if (typeHall == "3D")
        {
            return 40;
        }
        else if (typeHall == "Normal")
        {
            return 30;
        }
        throw runtime_error("wrong!");
    }
    void saveHall(string namebranch)
    {
        ofstream file("halls.txt", ios::app);

        file << "Branch  : " << namebranch << endl;
        file << "Hall  " << numberHall << endl;
        file << "Type  : " << typeHall << endl;
        file << "Capacity : " << capacityHall() << endl;
        file << "---------------------------------\n\n";
    }
    void saveHallData(string namebranch)
    {

        ofstream file("hall_data.txt", ios::app);

        file << namebranch << ","
             << numberHall << ","
             << typeHall << endl;
    }
    int number() { return numberHall; }
    string type() { return typeHall; }
};
// class VIPHall :public Hall {
//     public :
//     VIPHall(int num) : Hall(num , "VIP") {}
//     int ticketPrice() override
//     {
//         return 300;
//     }
// };
// class NormalHall : public Hall {
//     public :
//     NormalHall(int num) : Hall(num , "Normal") {}
//     int ticketPrice() override
//     {
//         return 150;
//     }
// };
// class Hall3D : public Hall {
//     public :
//     Hall3D(int num) : Hall(num ,"3D") {}
//     int ticketPrice() override
//     {
//         return 250 ;
//     }
// };
class Movie
{

private:
    string namemovie;
    int PublishnDate;
    double IMDB;

public:
    Movie(string name, int date, double imdb) : namemovie(name), PublishnDate(date), IMDB(imdb) {};

    void Movieinfo()
    {
        cout << "Name : " << namemovie;
        cout << "\nDate : " << PublishnDate;
        cout << "\nIMDB : " << IMDB << endl;
    }
    string NameMovie() { return namemovie; }
    int publishmovie() { return PublishnDate; }
    double IMDBmovie() { return IMDB; }
    void saveMovie()
    {
        ofstream file("movies.txt", ios::app);

        file << "Movie : " << namemovie << endl;
        file << "Year  : " << PublishnDate << endl;
        file << "IMDB  : " << IMDB << endl;
        file << "----------------------------------\n";
    }
    void saveMovieData(string namebranch)
    {
        ofstream file("movies_data.txt", ios::app);

        file << namebranch << ","
             << namemovie << ","
             << PublishnDate << ","
             << IMDB << endl;
    }
};
class Date
{
private:
    int year, month, day;

public:
    Date(int m, int d, int y = 1405) : year(y), month(m), day(d) {}

    void showdate()
    {
        cout << "" << year << "/" << month << "/" << day << "" << endl;
    }
    int getyear() { return year; }
    int getmonth() { return month; }
    int getday() { return day; }
};
class Reservation
{
private:
    static int nextId;
    int reservationId;
    int sansId;
    Customer customer;
    string movieName;
    int hallNumber;
    Date date;
    string time;
    int seatNumber;

public:
    Reservation(int sid, Customer c, string movie, int hall, Date d, string t, int seat) : sansId(sid), customer(c), movieName(movie), hallNumber(hall), date(d), time(t), seatNumber(seat), reservationId(++nextId) {}

    void showReservation()
    {
        cout << "\n===== Reservation =====\n";
        cout << "Reservation ID : " << reservationId << endl;
        cout << "Customer       : " << customer.namecustomer() << endl;
        cout << "Movie          : " << movieName << endl;
        cout << "Hall           : " << hallNumber << endl;
        cout << "Seat           : " << seatNumber << endl;
        cout << "Date           : ";
        date.showdate();
        cout << "Time           : " << time << endl;
    }
    void saveReservationData()
    {
        ofstream file("reservations_data.txt", ios::app);

        file << sansId << ","
             << reservationId << ","
             << customer.namecustomer() << ","
             << seatNumber
             << endl;
    }
};
int Reservation::nextId = 0;
class Ticket
{
private:
    static int nextId;
    int ticketId;
    int sansId;
    Customer customer;
    string movieName;
    int hallNumber;
    Date date;
    string time;
    int seatNumber;
    int price;

public:
    Ticket(int sid, Customer c, string movie, int hall, Date d, string t, int seat, int p) : sansId(sid), customer(c), movieName(movie),
                                                                                             hallNumber(hall), date(d), time(t), seatNumber(seat), price(p), ticketId(++nextId) {}

    void showTicket()
    {
        cout << "\n===== Ticket =====\n";
        cout << "Ticket ID  " << ticketId << endl;
        cout << "Customer  : " << customer.namecustomer() << endl;
        cout << "Movie     : " << movieName << endl;
        cout << "Hall      : " << hallNumber << endl;
        cout << "Seat      : " << seatNumber << endl;
        cout << "Date      : ";
        date.showdate();
        cout << "Time      : " << time << endl;
        cout << "Price     : " << price << "$" << endl;
    }

    string customerphone()
    {
        return customer.phonenum();
    }
    void saveTicket()
    {
        ofstream file("tickets.txt", ios::app);

        file << "Ticket ID : " << ticketId << endl;
        file << "Customer  : " << customer.namecustomer() << endl;
        file << "Movie     : " << movieName << endl;
        file << "Hall      : " << hallNumber << endl;
        file << "Seat      : " << seatNumber << endl;
        file << "Time      : " << time << endl;
        file << "Price     : " << price << "$" << endl;
        file << "---------------------------------\n\n";
    }
    void saveTicketData()
    {
        ofstream file("tickets_data.txt", ios::app);

        file << sansId << ","
             << ticketId << ","
             << customer.namecustomer() << ","
             << seatNumber << ","
             << price
             << endl;
    }
};
int Ticket::nextId = 0;
class Sans
{
private:
    Movie movie;
    Hall hall;
    Date date;
    string time;
    static int nextId;
    int sansId;
    vector<int> listreservedseat;
    vector<Reservation> listreserved;
    vector<Ticket> tickets;
    bool checkreservedseat(int a)
    {
        for (auto &number : listreservedseat)
        {
            if (number == a)
            {
                return true;
            }
        }
        return false;
    }

public:
    Sans(Movie m, Hall h, Date d, string t) : movie(m), hall(h), date(d), time(t), sansId(++nextId) {};

    void sansinfo()
    {
        cout << "Hall " << hall.number() << " ->" << hall.type() << endl;
        cout << "Date : ";
        date.showdate();
        cout << "Time : " << time << endl;
        cout << "Movie:" << movie.NameMovie() << endl;
        cout << "Price: " << hall.price() << "$" << endl;
        cout << "remaningCapacity : " << remainingCapacity();
    }
    void showsansSeat()
    {
        for (int i = 1; i <= hall.capacityHall(); i++)
        {
            if (checkreservedseat(i))
                cout << setw(4) << "R";
            else
                cout << setw(4) << i;

            if (i % 5 == 0)
                cout << endl;
        }
    }
    bool reserveSeat(int numberseat)
    {
        if (checkreservedseat(numberseat))
        {
            cout << "Seat already reserved.\n";
            return false;
        }
        else if (numberseat > 0 && numberseat <= hall.capacityHall())
        {
            listreservedseat.push_back(numberseat);
            return true;
        }
        else
        {
            cout << "Seat number is invalid .\n";
            return false;
        }
    }
    int remainingCapacity()
    {
        return (hall.capacityHall() - listreservedseat.size());
    }
    int numberhall()
    {
        return hall.number();
    }
    void savereserved(Reservation R)
    {
        listreserved.push_back(R);
    }
    void saveTicket(Ticket t)
    {
        tickets.push_back(t);
    }
    string Time()
    {
        return time;
    }
    void showticket()
    {
        for (auto &ticket : tickets)
        {
            ticket.showTicket();
        }
    }
    void showreserved()
    {
        for (auto &reserve : listreserved)
        {
            reserve.showReservation();
        }
    }
    int gettprice()
    {
        return hall.price();
    }
    int ID()
    {
        return sansId;
    }
    string getmovie()
    {
        return movie.NameMovie();
    }
    Date gettdate()
    {
        return date;
    }
    void showCustomerTickets(string customerphonenumber)
    {
        for (auto &ticket : tickets)
        {
            if (ticket.customerphone() == customerphonenumber)
            {
                ticket.showTicket();
            }
        }
    }
    void saveSansData(string branchName)
    {
        ofstream file("sanses_data.txt", ios::app);

        file << branchName << ","
             << movie.NameMovie() << ","
             << hall.number() << ","
             << date.getyear() << ","
             << date.getmonth() << ","
             << date.getday() << ","
             << time
             << endl;
    }
    void saveSans(string branchName)
    {
        ofstream file("sanses.txt", ios::app);

        file << "Branch : " << branchName << endl;
        file << "Movie  : " << movie.NameMovie() << endl;
        file << "Hall   : " << hall.number() << endl;
        file << "Date   : "
             << date.getyear() << "/"
             << date.getmonth() << "/"
             << date.getday() << endl;
        file << "Time   : " << time << endl;
        file << "--------------------------------------\n\n";
    }
    void loadSeat(int seat)
    {
        listreservedseat.push_back(seat);
    }
};
int Sans::nextId = 0;
class Branch
{
private:
    vector<Hall> listHalls;
    vector<Movie> movies;
    vector<Sans> listsans;
    string nameBranch;
    string addressBranch;

public:
    Branch(string name, string address) : nameBranch(name), addressBranch(address) {}

    void creatHall(int number, string type)
    {
        Hall newhall(number, type);
        listHalls.push_back(newhall);
    }
    Hall &findhall(int num)
    {
        for (auto &hall : listHalls)
        {
            if (num == hall.number())
            {
                return hall;
            }
        }
        throw runtime_error("Hall not found");
    }
    Movie &findmovie(string namemovie)
    {

        for (auto &movie : movies)
        {
            if (namemovie == movie.NameMovie())
            {
                return movie;
            }
        }
        throw runtime_error("Movie not found");
    }
    Sans &findsans(int id)
    {
        for (auto &sans : listsans)
        {
            if (id == sans.ID())
            {
                return sans;
            }
        }
        throw runtime_error("Sans not found");
    }

    void showhalls()
    {
        cout << "\n    ~ HALLS ~  \n";
        for (auto hall : listHalls)
        {
            cout << "hall " << hall.number() << " --> Type: " << hall.type() << "" << endl;
        }
    }
    void creatmovie(Movie &m)
    {
        movies.push_back(m);
    }
    void showmovies()
    {
        cout << "\n    ~MOVIES~     \n";
        for (auto movie : movies)
        {
            cout << "\nName : " << movie.NameMovie() << endl;
            cout << "Date : " << movie.publishmovie() << endl;
            cout << "IMDB : " << movie.IMDBmovie() << endl;
            cout << "------------------\n";
        }
    }
    void creatsans(Sans s)
    {
        listsans.push_back(s);
    }
    void showsans()
    {
        cout << "\n    ~SANS~  \n";
        for (auto &sanss : listsans)
        {
            sanss.sansinfo();
            cout << "\n------------------\n";
        }
    }
    void showsanschoice()
    {

        cout << "\n===== SANSES =====\n";

        for (auto &sans : listsans)
        {
            cout << "ID: " << sans.ID()
                 << " | Movie: " << sans.getmovie()
                 << " | Hall: " << sans.numberhall()
                 << " | Time: " << sans.Time()
                 << " | Price:" << sans.gettprice() << "$"
                 << endl;
        }
    }
    string name() { return nameBranch; }
    string addres() { return addressBranch; }
    void showCustomerTickets(string customerphone)
    {
        for (auto &sans : listsans)
        {
            sans.showCustomerTickets(customerphone);
        }
    }
    void saveBranch()
    {
        ofstream file("branches.txt", ios::app);

        file << "Branch  : " << nameBranch << endl;
        file << "Address : " << addressBranch << endl;
        file << "------------------------------------\n";
    }
    void saveBranchData()
    {
        ofstream file("branches_data.txt", ios::app);
        file << nameBranch << ","
             << addressBranch << endl;
    }
    // void Branchinfo(string name){}
};
class Cinema
{
private:
    string namecinema;
    string city;
    vector<Branch> listBranch;
    vector<Customer> customers;

public:
    Cinema(string name, string c) : namecinema(name), city(c) {};
    void addcustomer(Customer c)
    {
        customers.push_back(c);
    }
    vector<Customer> showcutomer()
    {
        return customers;
    }
    void CreatBranch(string namebranch, string address)
    {
        Branch newbranch(namebranch, address);
        listBranch.push_back(newbranch);
    }
    void allbranch()
    {
        cout << "\n    ~BRANCH~    ";
        for (auto branch : listBranch)
        {
            cout << "\nBranch : " << branch.name() << endl;
            cout << "Address: " << branch.addres() << endl;
            cout << "---------------------\n";
        }
    }

    Branch &findbranch(string name)
    {

        for (auto &branch : listBranch)
        {
            if (name == branch.name())
            {
                return branch;
            }
        }
        throw runtime_error("Branch not found");
    }
    void showCustomerTickets(string customerphone)
    {
        for (auto &branch : listBranch)
        {
            branch.showCustomerTickets(customerphone);
        }
    }

    void loadBranches()
    {
        ifstream file("branches_data.txt");

        string name, address;
        while (getline(file, name, ',') && getline(file, address))
        {
            CreatBranch(name, address);
        }
    }
    void loadMovies()
    {
        ifstream file("movies_data.txt");

        string branchName;
        string movieName;
        string imdbStr;
        string yearStr;

        while (getline(file, branchName, ',') &&
               getline(file, movieName, ',') &&
               getline(file, yearStr, ',') &&
               getline(file, imdbStr))
        {
            Movie m(movieName,
                    stoi(yearStr),
                    stod(imdbStr));

            findbranch(branchName).creatmovie(m);
        }
    }
    void loadHalls()
    {
        ifstream file("hall_data.txt");

        string branchName;
        string hallNumber;
        string hallType;

        while (getline(file, branchName, ',') &&
               getline(file, hallNumber, ',') &&
               getline(file, hallType))
        {
            findbranch(branchName).creatHall(stoi(hallNumber), hallType);
        }
    }
    void loadSanses()
    {
        ifstream file("sanses_data.txt");

        string branchName;
        string movieName;
        string hallNumber;
        string year;
        string month;
        string day;
        string time;

        while (getline(file, branchName, ',') &&
               getline(file, movieName, ',') &&
               getline(file, hallNumber, ',') &&
               getline(file, year, ',') &&
               getline(file, month, ',') &&
               getline(file, day, ',') &&
               getline(file, time))
        {
            try
            {
                Branch &branch = findbranch(branchName);

                Movie &movie = branch.findmovie(movieName);

                Hall &hall = branch.findhall(stoi(hallNumber));

                Date d(
                    stoi(year),
                    stoi(month),
                    stoi(day));

                Sans s(movie, hall, d, time);

                branch.creatsans(s);
            }
            catch (const exception &e)
            {
                cout << e.what() << endl;
            }
        }
    }
    Sans *findSansInCinema(int id)
    {
        for (auto &branch : listBranch)
        {
            try
            {
                return &branch.findsans(id);
            }
            catch (const exception &e)
            {
            }
        }

        return nullptr;
    }
    void loadTickets()
    {
        ifstream file("tickets_data.txt");

        string sansIdStr;
        string ticketIdStr;
        string customerName;
        string seatNumberStr;
        string priceStr;

        while (getline(file, sansIdStr, ',') &&
               getline(file, ticketIdStr, ',') &&
               getline(file, customerName, ',') &&
               getline(file, seatNumberStr, ',') &&
               getline(file, priceStr))
        {
            try
            {
                int sansId = stoi(sansIdStr);

                Sans *sans = findSansInCinema(sansId);

                if (sans == nullptr)
                    continue;

                Customer c(customerName, "loaded");

                Ticket t(
                    sansId,
                    c,
                    sans->getmovie(),
                    sans->numberhall(),
                    sans->gettdate(),
                    sans->Time(),
                    stoi(seatNumberStr),
                    stoi(priceStr));

                sans->saveTicket(t);
            }
            catch (const exception &e)
            {
                cout << e.what() << endl;
            }
        }
    }
    void loadReservations()
    {
        ifstream file("reservations_data.txt");

        string sansIdStr;
        string reservationIdStr;
        string customerName;
        string seatNumberStr;

        while (getline(file, sansIdStr, ',') &&
               getline(file, reservationIdStr, ',') &&
               getline(file, customerName, ',') &&
               getline(file, seatNumberStr))
        {
            try
            {
                int sansId = stoi(sansIdStr);

                Sans *sans = findSansInCinema(sansId);

                if (sans == nullptr)
                    continue;

                Customer c(customerName, "loaded");

                Reservation r(
                    sansId,
                    c,
                    sans->getmovie(),
                    sans->numberhall(),
                    sans->gettdate(),
                    sans->Time(),
                    stoi(seatNumberStr));

                sans->savereserved(r);

                sans->loadSeat(stoi(seatNumberStr));
            }
            catch (const exception &e)
            {
                cout << e.what() << endl;
            }
        }
    }
};
int main()

{  
    // string cinemaname;
    // string city;
    string cinemaname = "VENUSE";
    string city = "Qom";
    // cout << "Cinema Name : ";
    // cin >> cinemaname;
    // cout << "City : ";
    // cin >> city;
    Cinema cinema(cinemaname, city);
    cinema.loadBranches();
    cinema.loadMovies();
    cinema.loadHalls();
    cinema.loadSanses();
    cinema.loadReservations();
    cinema.loadTickets();
    while (true)
    {
        cout << "=========================================\n";
        cout << "     WELCOME TO " << cinemaname << " CINEMA MANAGEMENT\n";
        cout << "=========================================\n";
        cout << "1. Admin Login\n";
        cout << "2. Customer Panel\n";
        cout << "3. Exit\n";
        cout << "=========================================\n";
        cout << "Enter your choice : ";
        int choice;
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            Admin admin("yousef", "1001");
            string username;
            string password;
            cout << "\n";
            cout << "      #ADMIN LOGIN#     \n";
            cout << "# Username : ";
            cin >> username;
            cout << "# Password : ";
            cin >> password;

            if (admin.login(username, password))
            {
                bool adminpanel = true;
                while (adminpanel)
                {
                    cout << "\n=========================================\n";
                    cout << "              ADMIN PANEL\n";
                    cout << "=========================================\n";
                    cout << "1. Add Branch\n";
                    cout << "2. Show Branches\n";
                    cout << "3. Add Hall\n";
                    cout << "4. Add Movie\n";
                    cout << "5. Show Movies\n";
                    cout << "6. Add Sans\n";
                    cout << "7. Show Sans\n";
                    cout << "8. Show Reserved\n";
                    cout << "9. Show Tickets\n";
                    cout << "10. Show Custumers\n";
                    cout << "0. Logout\n";
                    cout << "=========================================\n";
                    cout << "Enter your choice : ";

                    int adminchoice;
                    cin >> adminchoice;

                    switch (adminchoice)
                    {
                    case 1:
                    {
                        string name;
                        string address;
                        cout << "Branch Name : ";
                        cin.ignore();
                        getline(cin, name);

                        cout << "Branch Address : ";
                        getline(cin, address);

                        cinema.CreatBranch(name, address);
                        Branch temp(name, address);
                        temp.saveBranch();
                        temp.saveBranchData();
                        cout << "Branch Added Successfully.\n";
                        break;
                    }
                    case 2:
                    {
                        cinema.allbranch();
                        break;
                    }
                    case 3:
                    {
                        string branchchoice;
                        cout << "For which branch?\n";
                        cinema.allbranch();
                        cout << "Name Branch : ";
                        cin >> branchchoice;
                        int numberhall;
                        string typehall;
                        cout << "    ~NEW HALL~  ";
                        cout << "\nNumber Hall : ";
                            cin >> numberhall;
                        
                        while (true)
                        {
                            cout << "Type Hall ? (Normal or VIP or 3D)  :";
                            cin >> typehall;
                            if (typehall == "VIP" || typehall == "Normal" || typehall == "3D")
                            {
                                break;
                            }
                            else
                            {
                                cout << "Invalid type.try again...\n\n";

                                continue;
                            }
                        }

                        try
                        {
                            cinema.findbranch(branchchoice).creatHall(numberhall, typehall);
                            cout << "Hall Added Successfully.\n";
                            Hall temp(numberhall, typehall);
                            temp.saveHall(branchchoice);
                            temp.saveHallData(branchchoice);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }

                        break;
                    }
                    case 4:
                    {
                        string branchchoice;
                        cout << "\nFor which branch?";
                        cinema.allbranch();
                        cout << "Name Branch : ";
                        cin >> branchchoice;
                        string name;
                        int date;
                        double imdb;
                        cout << "\n    ~NEW MOVIE~    \n";
                        cout << "Name :";
                        cin.ignore();
                        getline(cin, name);
                        cout << "IMDB : ";
                        cin >> imdb;
                        cout << "Published Date : ";
                        cin >> date;
                        Movie newmovie(name, date, imdb);
                        try
                        {
                            cinema.findbranch(branchchoice).creatmovie(newmovie);
                            cout << "Movie Added Successfully.\n";
                            newmovie.saveMovie();
                            newmovie.saveMovieData(branchchoice);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }

                        break;
                    }
                    case 5:
                    {
                        string branchchoice;
                        cout << "\nFor which branch?\n";
                        cinema.allbranch();
                        cout << "Name Branch : ";
                        cin >> branchchoice;
                        try
                        {
                            cinema.findbranch(branchchoice).showmovies();
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }
                        break;
                    }
                    case 6:
                    {
                        string branchchoice;
                        cout << "\nFor which branch?\n";
                        cinema.allbranch();
                        cout << "Which  Branch : ";
                        cin >> branchchoice;
                        Branch *branch = nullptr;
                        try
                        {
                            branch = &cinema.findbranch(branchchoice);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }
                        cout << "\n";
                        branch->showhalls();
                        int numberhall;
                        cout << "Which  Hall : ";
                        cin >> numberhall;

                        Hall *hallchoice = nullptr;
                        try
                        {
                            hallchoice = &branch->findhall(numberhall);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }

                        branch->showmovies();
                        string namemovie;
                        cin.ignore();
                        cout << "Which Movie ? ";
                        getline(cin, namemovie);
                        Movie *moviechoice = nullptr;
                        try
                        {
                            moviechoice = &branch->findmovie(namemovie);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }

                        int day, month;
                        cout << "Date : 1405 / ... / ... \n";
                        cout << "Month :";
                        cin >> month;
                        cout << "Day :";
                        cin >> day;
                        Date datesans(month, day);

                        string time;
                        cout << "Time  .. : ..  --> ";
                        cin >> time;

                        Sans newsans(*moviechoice, *hallchoice, datesans, time);
                        branch->creatsans(newsans);
                        cout << "Sans Added Successfully.\n";
                        newsans.saveSans(branchchoice);
                        newsans.saveSansData(branchchoice);

                        break;
                    }

                    case 7:
                    {

                        string branchchoice;
                        cout << "\nwhich branch?\n";
                        cinema.allbranch();
                        cout << "Name Branch : ";
                        cin >> branchchoice;
                        try
                        {
                            cinema.findbranch(branchchoice).showsans();
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }
                        break;
                    }

                    case 8:
                    {
                        string branchchoice;
                        cout << "For which branch?\n";
                        cinema.allbranch();
                        cout << "\nName Branch : ";
                        cin >> branchchoice;

                        Branch *branch = nullptr;
                        try
                        {
                            branch = &cinema.findbranch(branchchoice);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }
                        if (branch == nullptr)
                        {
                            break;
                        }
                        int idsans;
                        branch->showsanschoice();
                        cin >> idsans;
                        Sans *sanschoice = nullptr;
                        try
                        {
                            sanschoice = &branch->findsans(idsans);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }
                        if (sanschoice == nullptr)
                        {
                            break;
                        }
                        sanschoice->showreserved();
                        break;
                    }
                    case 9:
                    {
                        string branchchoice;
                        cout << "For which branch?\n";
                        cinema.allbranch();
                        cout << "\nName Branch : ";
                        cin >> branchchoice;

                        Branch *branch = nullptr;
                        try
                        {
                            branch = &cinema.findbranch(branchchoice);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }
                        if (branch == nullptr)
                        {
                            break;
                        }
                        int idsans;
                        branch->showsanschoice();
                        cin >> idsans;
                        Sans *sanschoice = nullptr;
                        try
                        {
                            sanschoice = &branch->findsans(idsans);
                        }
                        catch (const exception &e)
                        {
                            cout << e.what() << '\n';
                        }
                        if (sanschoice == nullptr)
                        {
                            break;
                        }
                        sanschoice->showticket();

                        break;
                    }

                    case 10:
                    {
                        for (auto &customer : cinema.showcutomer())
                        {
                            User *user = &customer;
                            user->showinfo();
                        }
                        break;
                    }

                    case 0:
                        cout << "Logging out...\n";
                        adminpanel = false;
                        break;

                    default:
                        cout << "Invalid choice!\n";
                    }
                }
            }
            // else
            // {
            //     cout << "      ~ Username or password is incorrect ~  \n";
            // }
            break;
        }
        case 2:
        {
            bool custumerpanel = true;
            while (custumerpanel)
            {
                cout << "\n=========================================\n";
                cout << "            CUSTOMER PANEL\n";
                cout << "=========================================\n";
                cout << "1. Reserve Ticket\n";
                cout << "2. Show My Tickets\n";
                cout << "0. Exit\n";
                cout << "=========================================\n";
                cout << "Enter your choice : ";

                int customerchoice;
                cin >> customerchoice;

                switch (customerchoice)
                {
                case 1:
                {
                    string namecustumer;
                    string phonenumber;
                    cout << "      ~ RESERVE TICKET ~  \n";
                    cout << "Name : ";
                    cin.ignore();
                    getline(cin, namecustumer);
                    cout << "Phone Number : ";
                    cin >> phonenumber;

                    Customer newcustumer(namecustumer, phonenumber);
                    cinema.addcustomer(newcustumer);
                    string branchchoice;
                    cinema.allbranch();
                    cout << "Choose Branch Name : ";
                    cin >> branchchoice;
                    Branch *branch = nullptr;
                    try
                    {
                        branch = &cinema.findbranch(branchchoice);
                    }
                    catch (const exception &e)
                    {
                        cout << e.what() << '\n';
                    }
                    if (branch == nullptr)
                    {
                        break;
                    }
                    int idsans;
                    branch->showsanschoice();
                    cin >> idsans;
                    Sans *sanschoice = nullptr;
                    try
                    {
                        sanschoice = &branch->findsans(idsans);
                    }
                    catch (const exception &e)
                    {
                        cout << e.what() << '\n';
                    }
                    if (sanschoice == nullptr)
                    {
                        break;
                    }
                    int countseat;
                    cout << "How many seats do you want to reserve? ";
                    cin >> countseat;
                    if (countseat > sanschoice->remainingCapacity())
                    {
                        cout << "Not enough seats available.\n";
                        break;
                    }
                    sanschoice->showsansSeat();
                    vector<int> selectedtseats;
                    for (int i = 1; i <= countseat; i++)
                    {
                        int seat;
                        cout << "Seat " << i << " : ";
                        cin >> seat;
                        if (!sanschoice->reserveSeat(seat))
                        {
                            continue;
                        }
                        selectedtseats.push_back(seat);
                    }
                    int totalprice = countseat * sanschoice->gettprice();
                    cout << "\n=================================\n";
                    cout << "         CINEMA TICKET\n";
                    cout << "=================================\n";
                    cout << "Customer : " << newcustumer.name() << endl;
                    cout << "Movie    : " << sanschoice->getmovie() << endl;
                    cout << "Hall     : " << sanschoice->numberhall() << endl;
                    cout << "Date     : ";
                    sanschoice->gettdate().showdate();
                    cout << "Time     : " << sanschoice->Time() << endl;
                    cout << "Seats    : ";
                    for (auto seat : selectedtseats)
                    {
                        cout << seat << " , ";
                    }
                    cout << endl;
                    cout << "Count    : " << selectedtseats.size() << endl;
                    cout << "Price a ticket: " << sanschoice->gettprice() << "$" << endl;
                    cout << "Total price: " << totalprice << "$" << endl;

                    cout << "=================================\n";
                    cout << "     ENJOY YOUR MOVIE :)\n";
                    cout << "=================================\n";

                    for (auto seat : selectedtseats)
                    {
                        Reservation newreserve(sanschoice->ID(), newcustumer, sanschoice->getmovie(), sanschoice->numberhall(),
                                               sanschoice->gettdate(), sanschoice->Time(), seat);
                        sanschoice->savereserved(newreserve);
                        newreserve.saveReservationData();

                        Ticket newticket(sanschoice->ID(), newcustumer, sanschoice->getmovie(), sanschoice->numberhall(),
                                         sanschoice->gettdate(), sanschoice->Time(), seat, sanschoice->gettprice());
                        sanschoice->saveTicket(newticket);

                        newticket.saveTicket();
                        newticket.saveTicketData();
                    }

                    break;
                }
                case 2:
                {
                    string customerphone;
                    cout << "Customer Phonenumber : ";
                    cin.ignore();
                    getline(cin, customerphone);
                    cinema.showCustomerTickets(customerphone);
                    break;
                }
                case 0:
                {
                    custumerpanel = false;
                    break;
                }
                }
            }
            break;
        }
        case 3:
            exit(0);
            break;

        default:
            cout << "invalide choice...";
            break;
        }
    }
}