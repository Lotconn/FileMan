#include <private/fileman_p.hpp>

rm_file_t::rm_file_t() : d{ new FileManPrivateData } { }

rm_file_t::rm_file_t(int status_l, int status_b) : d{ new FileManPrivateData }
{
    this->setStatus_b(status_b);
    this->setStatus_l(status_l);
}

rm_file_t::rm_file_t(const rm_file_t &other)     = default;
rm_file_t::rm_file_t(rm_file_t &&other) noexcept = default;
rm_file_t::~rm_file_t()                          = default;

auto rm_file_t::operator=(const rm_file_t &other) -> rm_file_t &     = default;
auto rm_file_t::operator=(rm_file_t &&other) noexcept -> rm_file_t & = default;

auto comparesEqual(const rm_file_t &lhs, const rm_file_t &rhs) noexcept -> bool
// Private, friend
{
    if (lhs.d == rhs.d)
        return true;

    if (lhs.d == nullptr || rhs.d == nullptr)
        return false;

    return lhs.d->m_status_b == rhs.d->m_status_b && lhs.d->m_status_l == rhs.d->m_status_l;
}

// True only after this object has been moved-from. A default-constructed rm_file_t is never null.
auto rm_file_t::isNull() const -> bool
{
    return this->d == nullptr;
}

auto rm_file_t::setStatus_b(int status_b) -> void
{
    if (!this->isNull() && this->d.constData()->m_status_b != status_b)
        this->d->m_status_b = status_b;
}

auto rm_file_t::setStatus_l(int status_l) -> void
{
    if (!this->isNull() && this->d.constData()->m_status_l != status_l)
        this->d->m_status_l = status_l;
}

auto rm_file_t::status_b() const -> int
{
    return (this->isNull()) ? -1 : this->d->m_status_b;
}

auto rm_file_t::status_l() const -> int
{
    return (this->isNull()) ? -1 : this->d->m_status_l;
}