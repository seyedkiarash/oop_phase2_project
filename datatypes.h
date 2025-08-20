// =======================================================================
// =======================================================================
//
//   FILE: src/Core/datatypes.h (FIXED)
//
// =======================================================================
// =======================================================================

#ifndef DATATYPES_H
#define DATATYPES_H

#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

#include "cereal/types/polymorphic.hpp"
#include "cereal/types/vector.hpp"
#include "cereal/types/string.hpp"
#include "cereal/archives/binary.hpp"

class Node {
private:
    std::string name;
    double voltage = 0.0;
    double x = 0.0, y = 0.0;

public:
    Node(const std::string& n = "", double posX = 0.0, double posY = 0.0)
        : name(n), x(posX), y(posY) {}

    std::string getName() const { return name; }
    void setName(const std::string& newName) { name = newName; }
    double getVoltage() const { return voltage; }
    void setVoltage(double v) { voltage = v; }

    // --- FIX: Added missing getter methods ---
    double getX() const { return x; }
    double getY() const { return y; }

    template<class Archive>
    void serialize(Archive & ar) {
        ar(name, voltage, x, y);
    }
};

class Element {
public:
    virtual ~Element() = default;
    std::string name;
    std::shared_ptr<Node> node1, node2;
    virtual std::string getType() const = 0;
    template<class Archive>
    void serialize(Archive & ar) { ar(name, node1, node2); }
};
class SubCircuit : public Element {
public:
    std::vector<std::shared_ptr<Element>> internalElements;
    std::string getType() const override { return "SubCircuit"; }
    template<class Archive>
    void serialize(Archive & ar) {
        ar(cereal::base_class<Element>(this), internalElements);
    }
};
class Resistor : public Element {
public:
    double resistance;
    std::string getType() const override { return "Resistor"; }
    template<class Archive>
    void serialize(Archive & ar) { ar(cereal::base_class<Element>(this), resistance); }
};
class Capacitor : public Element {
public:
    double capacitance;
    std::string getType() const override { return "Capacitor"; }
    template<class Archive>
    void serialize(Archive & ar) { ar(cereal::base_class<Element>(this), capacitance); }
};
class Inductor : public Element {
public:
    double inductance;
    double current = 0.0;
    std::string getType() const override { return "Inductor"; }
    template<class Archive>
    void serialize(Archive & ar) { ar(cereal::base_class<Element>(this), inductance, current); }
};
class VoltageSource : public Element {
public:
    double voltage;
    std::string getType() const override { return "VoltageSource"; }
    template<class Archive>
    void serialize(Archive & ar) { ar(cereal::base_class<Element>(this), voltage); }
};

CEREAL_REGISTER_TYPE(Resistor);
CEREAL_REGISTER_TYPE(Capacitor);
CEREAL_REGISTER_TYPE(Inductor);
CEREAL_REGISTER_TYPE(VoltageSource);
CEREAL_REGISTER_TYPE(SubCircuit);
CEREAL_REGISTER_POLYMORPHIC_RELATION(Element, Resistor)
CEREAL_REGISTER_POLYMORPHIC_RELATION(Element, Capacitor)
CEREAL_REGISTER_POLYMORPHIC_RELATION(Element, Inductor)
CEREAL_REGISTER_POLYMORPHIC_RELATION(Element, VoltageSource)
CEREAL_REGISTER_POLYMORPHIC_RELATION(Element, SubCircuit)

struct SimulationSettings {
    enum AnalysisType { Transient, AC, Phase };
    AnalysisType type = Transient;
    double t_stop = 1e-3;
    double t_start = 0.0;
    double t_step = 1e-6;
    enum SweepType { Linear, Octave, Decade };
    SweepType sweepType = Linear;
    double f_start = 1, f_stop = 1e6;
    int points = 100;
    double base_freq = 1000;
    double p_start = 0, p_stop = 360;
    int points_phase = 100;

    template<class Archive>
    void serialize(Archive & ar) {
        ar(type, t_stop, t_start, t_step, sweepType, f_start, f_stop, points, base_freq, p_start, p_stop, points_phase);
    }
};

class Project {
public:
    std::vector<std::shared_ptr<Element>> elements;
    std::vector<std::shared_ptr<Node>> nodes;
    SimulationSettings settings;
    std::string lastAnalysisResultPath;
    void clear() {
        elements.clear();
        nodes.clear();
        lastAnalysisResultPath.clear();
    }
    template<class Archive>
    void serialize(Archive & ar) {
        ar(elements, nodes, settings, lastAnalysisResultPath);
    }
};

#endif // DATATYPES_H