#include "../wolf/wolf.h"
#include "../samplefw/SampleRunner.h"
#include "SamplePlane.h"

class Cityscape : public wolf::App
{
public:
    Cityscape() : App("Cityscape")
    {
        m_sampleRunner.addSample(new SamplePlane(this));
    }

    void update(float dt) override
    {
        m_sampleRunner.update(dt);
    }

    void render() override
    {
        m_sampleRunner.render(m_width, m_height);
    }

private:
    SampleRunner m_sampleRunner;
};

int main(int, char**)
{
    Cityscape app;
    app.run();
}