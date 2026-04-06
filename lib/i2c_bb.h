#ifndef I2C_BB
#define I2C_BB

class I2C_Wire {
    private:
        int _SCL;
        int _SDA;

    public:
        I2C_Wire(int SCL, int SDA);
        int start();
        int stop();
};

#endif