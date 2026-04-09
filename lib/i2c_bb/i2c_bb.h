#ifndef I2C_BB
#define I2C_BB

class I2C_Wire {
    private:
        int _SCL;
        int _SDA;
        void writePin(int pin, int mode);

    public:
        I2C_Wire(int SCL, int SDA);
        void start();
        void stop();
        int writeByte(int byte);
};

#endif