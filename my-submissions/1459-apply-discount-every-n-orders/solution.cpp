class Cashier {
private:
    int discount;
    int count = 0;
    int n;
    int priceMap[201] = {0};
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        for(int i=0;i<products.size();i++){
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        count++;
        double subTotal = 0.0;
        for(int i=0;i<product.size();i++){
            subTotal += static_cast<double> (priceMap[product[i]])*amount[i];
        }
        if(count%n==0){
            return subTotal*((100.0-discount)/100.0);
        }
        return subTotal;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
