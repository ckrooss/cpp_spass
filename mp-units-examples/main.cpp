import std;
import mp_units;

using namespace mp_units;
using namespace mp_units::si::unit_symbols;
using mp_units::isq::thermodynamic_temperature;
using mp_units::usc::unit_symbols::deg_F;
using mp_units::utility::uncertain;

void controller(QuantityPointOf<thermodynamic_temperature> auto gt_ist,
                QuantityPointOf<thermodynamic_temperature> auto gt_soll,
                QuantityOf<thermodynamic_temperature> auto gt_delta) {
    std::println("gtIst = {} ({})", gt_ist, gt_ist.in(deg_F));
    std::println("gtSoll = {} ({})", gt_soll, gt_soll.in(deg_F));
    std::println("delta = {} ({})", gt_delta, gt_delta.in(deg_F));

    auto avg = midpoint(gt_ist, gt_soll);
    std::println("Average temperature: {} ({})", avg, avg.in(deg_F));

    quantity length = uncertain{12.0, 0.1} * cm;
    quantity k_local = uncertain{401.0, 1.0} * W / (m * K);
    quantity power = k_local * gt_delta * length;
    std::println("conductivity: {} at {} -> {}", k_local, gt_ist, power.in(W));
}

int main() {
    auto gt_ist = point<deg_C>(19.0);
    auto gt_soll = point<deg_C>(250.0);
    auto gt_delta = gt_soll - gt_ist;

    controller(gt_ist, gt_soll, gt_delta);
    //controller(point<si::pascal>(0.0), point<si::pascal>(100.0), delta<si::pascal>(5.0));
}
