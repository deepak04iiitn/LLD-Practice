#include <bits/stdc++.h>
using namespace std;

enum class seatStatus {
    AVAILABLE,
    IN_HOLD,
    BOOKED
};


class User {
    private:
        string name;
        int userid;

    public:
        User(string name , int id) : name(name) , userid(id) {};

        string getName() {
            return name;
        }

        int getUserid() {
            return userid;
        }
};


class Seat {
    private:
        int seatNum;
        seatStatus status;

    public:
        Seat(int num) : seatNum(num) {
            status = seatStatus::AVAILABLE;
        }

        void setStatus(seatStatus st) {
            status = st;
        }

        int getSeatNum() {
            return seatNum;
        }

        seatStatus getSeatStatus() {
            return status;
        }
};


class Show {
    private:
        int showid;
        string showName;
        string time;
        int price;

    public:
        Show(int id , string name , string time , int price) : showid(id) , showName(name) , time(time) , price(price) {};

        int getShowid() {
            return showid;
        }

        string getShowname() {
            return showName;
        }

        string getShowTime() {
            return time;
        }

        int getShowPrice() {
            return price;
        }
};


class Movie {
    private:
        int movieid;
        string name;
    
    public:
        Movie(int id , string name) : movieid(id) , name(name) {};

        int getMovieid() {
            return movieid;
        }

        string getMoviename() {
            return name;
        }
};


class Screen {
    private:
        int screenid;
        string screenName;

    public:
        Screen(int id , string name) : screenid(id) , screenName(name) {};

        int getScreenId() {
            return screenid;
        }

        string getScreenName() {
            return screenName;
        }
};


class Theater {
    private:
        int tid;
        string tname;
        string location;

    public:
        Theater(int id , string name , string loc) : tid(id) , tname(name) , location(loc) {};

        int getTheaterId() {
            return tid;
        }

        string getTheaterName() {
            return tname;
        }

        string getTheaterLocation() {
            return location;
        }  
};


class PaymentStrategy {
    public:
        virtual void pay(int amount) = 0;
        virtual ~PaymentStrategy() {};
};

class CreditCardPayment : public PaymentStrategy {
    public:
        void pay(int amount) override {
            cout << "Paid " << amount << " using Credit Card\n";
        }
};

class UPIPayment : public PaymentStrategy {
    public:
        void pay(int amount) override {
            cout << "Paid " << amount << " using UPI\n";
        }
};


class PaymentManager {
    private: 
        PaymentStrategy* strategy;

    public:
        PaymentManager(PaymentStrategy* s) : strategy(s) {};

        void checkout(int amount) {
            strategy -> pay(amount);
        }
};


class TheaterManager {
    private:
        User* user;
        Theater* th;
        Movie* mov;
        Screen* sc;
        Show* sh;
        Seat* st;

        unordered_map<Theater* , vector<Screen*>>screensToTheater;
        unordered_map<Theater* , vector<Movie*>>moviesToTheater;
        unordered_map<Movie* , vector<Show*>>showsToMovie;
        map<pair<Screen* , Show*> , vector<Seat*>>seatsToScreen;
        unordered_map<Show* , Screen*>showToScreen;

        PaymentManager* paymentManager;

        mutex mtx;

    public:
        TheaterManager(PaymentManager* pm) : paymentManager(pm) {};

        void addScreenToTheater(Theater* th , Screen* sc) {
            screensToTheater[th].push_back(sc);
        }

        void addMovieToTheater(Theater* th , Movie* mov) {
            moviesToTheater[th].push_back(mov);
        }

        void addShowToMovie(Movie* mov , Show* sh) {
            showsToMovie[mov].push_back(sh);
        }

        void addSeatToScreen(Screen* sc, Show* sh, Seat* st) {
            seatsToScreen[{sc, sh}].push_back(st);
        }

        void MapShowToScreen(Screen* sc , Show* sh) {
            showToScreen[sh] = sc;
        }

        void bookSeat(Theater* th , Movie* mov , Show* sh) {

            // Get all the movies of the desired theater and find desired movie 
            Movie* desiredMovie;
            vector<Movie*>movies = moviesToTheater[th];
            for(auto movie : movies) {
                if(movie -> getMovieid() == mov -> getMovieid()) {
                    desiredMovie = movie;
                    break;
                }
            }

            // then get all the shows of that movie and find our desired show
            Show* desiredShow;
            vector<Show*>shows = showsToMovie[desiredMovie];
            for(auto show : shows) {
                if(show -> getShowid() == sh -> getShowid()) {
                    desiredShow = show;
                    break;
                }
            }

            int amount = desiredShow -> getShowPrice();

            // then get the screen for that show
            Screen* sc = showToScreen[desiredShow];

            // apply lock
            lock_guard<mutex> lock(mtx);

            // then get the seats for that screen and show
            vector<Seat*>seats = seatsToScreen[{sc , desiredShow}];

            // now check which of them is empty & choose the seat (for now just select the 1st empty seat)
            Seat* firstEmptySeat;
            for(auto seat : seats) {
                if(seat -> getSeatStatus() == seatStatus::AVAILABLE) {
                    firstEmptySeat = seat;
                    break;
                }
            }

            // change the status to in_hold
            firstEmptySeat -> setStatus(seatStatus::IN_HOLD);


            // call payment manager checkout
            paymentManager -> checkout(amount);

            firstEmptySeat -> setStatus(seatStatus::BOOKED);
        }
};


int main() {

    User* u1 = new User("Deepak" , 1);

    cout << "User named : " << u1 -> getName() << " has been created successfully" << endl;

    Theater* th1 = new Theater(1 , "Theater1" , "Basti");

    cout << "Theater created successfully : " << th1 -> getTheaterName() << endl;

    Movie* mv1 = new Movie(1 , "Avengers");

    cout << "Movie created successfully : " << mv1 -> getMoviename() << endl;

    Screen* sc1 = new Screen(1 , "S1");

    cout << "Screen created successfully : " << sc1 -> getScreenName() << endl;

    Show* sh1 = new Show(1 , "Avengers_1" , "9:00 am" , 250);

    cout << "Show created successfully : " << sh1 -> getShowname() << endl;

    Show* sh2 = new Show(2 , "Avengers_2" , "9:00 pm" , 200);

    cout << "Show created successfully : " << sh2 -> getShowname() << endl;

    Seat* st1 = new Seat(1);
    Seat* st2 = new Seat(2);

    Seat* st3 = new Seat(3);
    Seat* st4 = new Seat(4);

    cout << "4 seats has been created successfully!" << endl;

    PaymentManager* pm = new PaymentManager(new UPIPayment());
    TheaterManager* theatermanager = new TheaterManager(pm);

    theatermanager -> addScreenToTheater(th1 , sc1);
    theatermanager -> addMovieToTheater(th1 , mv1);
    theatermanager -> addShowToMovie(mv1 , sh1);
    theatermanager -> addShowToMovie(mv1 , sh2);
    theatermanager -> MapShowToScreen(sc1 , sh1);
    theatermanager -> MapShowToScreen(sc1 , sh2);

    theatermanager -> addSeatToScreen(sc1, sh1 , st1);
    theatermanager -> addSeatToScreen(sc1, sh1 , st2);

    theatermanager -> addSeatToScreen(sc1, sh2 , st3);
    theatermanager -> addSeatToScreen(sc1, sh2 , st4);

    theatermanager -> bookSeat(th1, mv1, sh2);

    cout << "Your ticket for movie : " << mv1 -> getMoviename() << " , at theater : " << th1 -> getTheaterName() << " , for show : " << sh2 -> getShowname() << " has been booked successfully!" << endl;

    return 0;
}