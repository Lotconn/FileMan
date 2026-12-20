#include <private/fileman_p.hpp>

add_file_t::add_file_t() : d{ new FileManPrivateData } { }

add_file_t::add_file_t(int status, const QUrl &location, const QString &id)
    : d{ new FileManPrivateData }
{
    this->setId(id);
    this->setLocation(location);
    this->setStatus(status);
}

add_file_t::add_file_t(const add_file_t &other)     = default;
add_file_t::add_file_t(add_file_t &&other) noexcept = default;
add_file_t::~add_file_t()                           = default;

auto add_file_t::operator=(const add_file_t &other) -> add_file_t &     = default;
auto add_file_t::operator=(add_file_t &&other) noexcept -> add_file_t & = default;

auto comparesEqual(const add_file_t &lhs, const add_file_t &rhs) noexcept -> bool
// Private, friend
{
    if (lhs.d == rhs.d)
        return true;

    if (lhs.d == nullptr || rhs.d == nullptr)
        return false;

    return lhs.d->m_status == rhs.d->m_status && lhs.d->m_location == rhs.d->m_location
            && lhs.d->m_id == rhs.d->m_id;
}

auto add_file_t::id() const -> QString
{
    return (this->isNull()) ? QString{ } : this->d->m_id;
}

// True only after this object has been moved-from. A default-constructed add_file_t is never null.
auto add_file_t::isNull() const -> bool
{
    return (this->d == nullptr);
}

auto add_file_t::location() const -> QUrl
{
    return (this->isNull()) ? QUrl{ } : this->d->m_location;
}

auto add_file_t::status() const -> int
{
    return (this->isNull()) ? -1 : this->d->m_status;
}

auto add_file_t::setId(const QString &id) -> void
{
    if (!this->isNull() && this->d.constData()->m_id != id)
        this->d->m_id = id;
}

auto add_file_t::setLocation(const QUrl &location) -> void
{
    if (!this->isNull() && this->d.constData()->m_location != location)
        this->d->m_location = location;
}

auto add_file_t::setStatus(int status) -> void
{
    if (!this->isNull() && this->d.constData()->m_status != status)
        this->d->m_status = status;
}