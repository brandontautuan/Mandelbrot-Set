#include "ComplexPlane.h"
#include <complex>

using namespace sf;

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
: m_pixelSize(pixelWidth, pixelHeight),
  m_aspectRatio(static_cast<float>(pixelHeight) / static_cast<float>(pixelWidth)),
  m_planeCenter(0.f, 0.f),
  m_planeSize(BASE_WIDTH, BASE_HEIGHT * m_aspectRatio),
  m_vArray(Points, pixelWidth * pixelHeight)
{
}

void ComplexPlane::updateRender()
{
    unsigned int width = m_pixelSize.x;
    unsigned int height = m_pixelSize.y;

    for (unsigned int i = 0; i < height; ++i)
    {
        for (unsigned int j = 0; j < width; ++j)
        {
            std::size_t index = j + i * width;
            m_vArray[index].position = Vector2f(static_cast<float>(j), static_cast<float>(i));

            Vector2f coord = mapPixelToCoords(Vector2i(j, i));
            std::size_t count = countIterations(coord);

            Uint8 shade;
            if (count >= MAX_ITER)
            {
                shade = 0;
            }
            else
            {
                float t = static_cast<float>(count) / static_cast<float>(MAX_ITER);
                shade = static_cast<Uint8>(255.f * t);
            }

            m_vArray[index].color = Color(shade, shade, shade);
        }
    }
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
    target.draw(m_vArray, states);
}

std::size_t ComplexPlane::countIterations(sf::Vector2f coord)
{
    std::complex<double> c(coord.x, coord.y);
    std::complex<double> z(0.0, 0.0);

    std::size_t count = 0;
    while (std::abs(z) < 2.0 && count < MAX_ITER)
    {
        z = z * z + c;
        ++count;
    }

    return count;
}

sf::Vector2f ComplexPlane::mapPixelToCoords(sf::Vector2i pixel)
{
    float width = static_cast<float>(m_pixelSize.x);
    float height = static_cast<float>(m_pixelSize.y);

    float minReal = m_planeCenter.x - m_planeSize.x / 2.0f;
    float maxReal = m_planeCenter.x + m_planeSize.x / 2.0f;

    float minImag = m_planeCenter.y - m_planeSize.y / 2.0f;
    float maxImag = m_planeCenter.y + m_planeSize.y / 2.0f;

    float x = (static_cast<float>(pixel.x) / width) * (maxReal - minReal) + minReal;

    float yNorm = static_cast<float>(pixel.y) / height;
    float y = maxImag - yNorm * (maxImag - minImag);

    return Vector2f(x, y);
}
