#include <Eigen/Dense>
#include <cmath>
#include <iostream>

int main()
{
    // 热身：先看一个点加上一段位移。第三个数是 w。
    const Eigen::Vector3d p(2.0, 1.0, 1.0);
    const Eigen::Vector3d offset(1.0, 2.0, 0.0);
    const Eigen::Vector3d moved = p + offset;

    std::cout << "P = " << p.transpose() << '\n';
    std::cout << "P + offset = " << moved.transpose() << '\n';

    Eigen::Matrix3d R1,R2;

    // 易错点 1：sin 和 cos 接收弧度。直接写 cos(45) 会计算 45 弧度的余弦。
    // std::acos(-1.0) 得到 π，角度乘以 π / 180 后，45° 就变成 π / 4 弧度。
    double angle = 45.0 * std::acos(-1.0) / 180.0;
    R1 << std::cos(angle), -sin(angle), 0,
        std::sin(angle), cos(angle), 0,
        0, 0, 1;
    std::cout << R1 * p << std::endl;

    // R2 的最后一列表示向右平移 1、向上平移 2。这里单独验证平移。
    R2 << 1, 0, 1,
        0, 1, 2,
        0, 0, 1;
    std::cout << R2 * p << std::endl;

    // 易错点 2：p 是列向量，变换从右往左作用。R2 * (R1 * p) 先旋转再平移。
    // 交换成 R1 * R2 * p 会先平移再旋转，连平移产生的位移也会一起旋转。
    std::cout << R2 * R1 * p << std::endl;
    return 0;
}
