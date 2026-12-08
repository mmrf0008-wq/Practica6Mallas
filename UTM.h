//
// Created by almar on 16/11/2026.
//

#ifndef PRACTICA5_HASH_UTM_H
#define PRACTICA5_HASH_UTM_H


class UTM {
private:
    float x;
    float y;
public:
    UTM();
    UTM(float x, float y);
    UTM(const UTM &orig);
    ~UTM();
    void setx(float x);
    void sety(float y);
    float getx() const;
    float gety() const;
    float distancia2(const UTM &otra);

    friend bool operator==(const UTM &lhs, const UTM &rhs);
};


#endif //PRACTICA5_HASH_UTM_H