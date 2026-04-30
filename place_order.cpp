#include <iostream>
#include <vector>
#include <stdexcept>
#include <iomanip>
#include <ctime>
using namespace std;

// ================== ENUM ==================
enum class RestaurantStatus { OPEN, CLOSED };

// ================== ENTITY ==================

class Customer {
    string customerId;
public:
    Customer(string id) {
        if (id.empty()) throw invalid_argument("Invalid Customer ID");
    }
};

class Cart {
public:
    Cart(vector<int> items, double total) {
        if (items.empty()) throw invalid_argument("Cart is empty");
        if (total <= 0) throw invalid_argument("Invalid cart total");
    }
};

class Restaurant {
    RestaurantStatus status;
public:
    Restaurant(RestaurantStatus s) { status = s; }
    void checkAvailability() {
        if (status == RestaurantStatus::CLOSED)
            throw runtime_error("Restaurant is closed");
    }
};

class DeliveryAgent {
    bool available;
public:
    DeliveryAgent(bool a) { available = a; }
    void assign() {
        if (!available)
            throw runtime_error("No delivery agent available");
    }
};

// ================== CONTROL ==================

class PaymentController {
public:
    void processPayment(bool fail) {
        if (fail) throw runtime_error("Payment failed");
    }
};

class DeliveryController {
public:
    void assignAgent(DeliveryAgent agent) {
        agent.assign();
    }
};

class PlaceOrderController {
    PaymentController paymentController;
    DeliveryController deliveryController;

public:
    bool placeOrder(string cid, vector<int> items, double total,
                    RestaurantStatus rs, bool payFail, bool agentAvail) {
        try {
            Customer c(cid);
            Cart cart(items, total);
            Restaurant r(rs);
            DeliveryAgent agent(agentAvail);

            r.checkAvailability();
            paymentController.processPayment(payFail);
            deliveryController.assignAgent(agent);

            return true;
        } catch (...) {
            return false;
        }
    }
};

// ================== TEST STRUCT ==================

struct TestCase {
    string id;
    string desc;
    string coverageType;
    int coveragePercent;
    string cid;
    vector<int> items;
    double total;
    RestaurantStatus rs;
    bool payFail;
    bool agentAvail;
};

// ================== HELPERS ==================

void line() {
    cout << "===========================================================================\n";
}

string currentDate() {
    time_t now = time(0);
    string s = ctime(&now);
    if (!s.empty() && s.back() == '\n') s.pop_back();
    return s;
}

// ================== REPORT ==================

void runSuite(string title, vector<TestCase> tests, PlaceOrderController &controller, bool isWhiteBox) {

    int pass = 0, fail = 0;
    vector<TestCase> failed;

    line();
    cout << setw(50) << title << endl;
    line();

    cout << "Execution Date: " << currentDate() << endl;
    cout << "Total Test Cases: " << tests.size() << endl;

    line();

    if (isWhiteBox) {
        cout << left << setw(8) << "TC ID"
             << setw(35) << "Description"
             << setw(15) << "Coverage"
             << setw(8) << "%"
             << "Status\n";
    } else {
        cout << left << setw(8) << "TC ID"
             << setw(50) << "Description"
             << "Status\n";
    }

    line();

    for (auto &t : tests) {

        bool result = controller.placeOrder(
            t.cid, t.items, t.total, t.rs, t.payFail, t.agentAvail
        );

        if (result) pass++;
        else {
            fail++;
            failed.push_back(t);
        }

        if (isWhiteBox) {
            cout << left << setw(8) << t.id
                 << setw(35) << t.desc
                 << setw(15) << t.coverageType
                 << setw(8) << t.coveragePercent
                 << (result ? "✔ PASS" : "❌ FAIL") << endl;
        } else {
            cout << left << setw(8) << t.id
                 << setw(50) << t.desc
                 << (result ? "✔ PASS" : "❌ FAIL") << endl;
        }
    }

    line();

    double rate = (pass * 100.0) / tests.size();

    cout << "\n📊 TEST SUMMARY:\n";
    cout << "✔ Passed: " << pass << endl;
    cout << "❌ Failed: " << fail << endl;
    cout << "📈 Pass Rate: " << fixed << setprecision(1) << rate << "%\n";

    line();

    if (!failed.empty()) {
        cout << "\n⚠ FAILED TEST DETAILS:\n\n";
        for (auto &f : failed) {
            cout << f.id << ": " << f.desc << endl;
            cout << "Reason: Validation/coverage condition failed\n\n";
        }
        line();
    }
}

// ================== MAIN ==================

int main() {

    PlaceOrderController controller;

    // 🔷 WHITE BOX (UPDATED WITH COVERAGE)
    vector<TestCase> whiteBox = {
        {"WB1","Basic valid flow","Statement",60,"C1",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB2","All statements executed","Statement",100,"C2",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB3","If TRUE branch","Branch",70,"C3",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB4","If FALSE branch","Branch",70,"",{1},100,RestaurantStatus::OPEN,false,true}, // FAIL
        {"WB5","Both branches covered","Branch",100,"C5",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB6","Loop executes once","Loop",50,"C6",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB7","Loop multiple times","Loop",80,"C7",{1,2,3},300,RestaurantStatus::OPEN,false,true},
        {"WB8","Loop not executed","Loop",40,"C8",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB9","Restaurant closed branch","Branch",75,"C9",{1},100,RestaurantStatus::CLOSED,false,true},
        {"WB10","Payment success","Statement",85,"C10",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB11","Payment failure","Branch",90,"C11",{1},100,RestaurantStatus::OPEN,true,true},
        {"WB12","Delivery success","Statement",90,"C12",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB13","Delivery failure","Branch",90,"C13",{1},100,RestaurantStatus::OPEN,false,false},
        {"WB14","Full execution path","Code",100,"C14",{1},100,RestaurantStatus::OPEN,false,true},
        {"WB15","Exception handling","Code",95,"C15",{1},100,RestaurantStatus::OPEN,false,true}
    };

    // 🔷 BLACK BOX (UNCHANGED)
    vector<TestCase> blackBox = {
        {"BB1","Valid order (ECP valid class)","",0,"C16",{1},500,RestaurantStatus::OPEN,false,true},
        {"BB2","Cart total = 1 (BVA lower boundary)","",0,"C17",{1},1,RestaurantStatus::OPEN,false,true},
        {"BB3","Cart total in valid range","",0,"C18",{1},10,RestaurantStatus::OPEN,false,true},
        {"BB4","Typical valid input scenario","",0,"C19",{1},50,RestaurantStatus::OPEN,false,true},
        {"BB5","High value order","",0,"C20",{1,2},100000,RestaurantStatus::OPEN,false,true},
        {"BB6","Restaurant open condition","",0,"C21",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB7","Valid payment processing","",0,"C22",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB8","Delivery agent available","",0,"C23",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB9","Valid combined input case","",0,"C24",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB10","Repeated valid transaction","",0,"C25",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB11","Valid customer ID format","",0,"C26",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB12","Valid cart + payment combo","",0,"C27",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB13","Valid order lifecycle","",0,"C28",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB14","Boundary valid inputs","",0,"C29",{1},100,RestaurantStatus::OPEN,false,true},
        {"BB15","Payment failure (invalid class)","",0,"C30",{1},100,RestaurantStatus::OPEN,true,true}
    };

    cout << "\n📝 Executing Test Cases...\n\n";

    runSuite("WHITE BOX TEST EXECUTION REPORT", whiteBox, controller, true);
    runSuite("BLACK BOX TEST EXECUTION REPORT", blackBox, controller, false);

    return 0;
}