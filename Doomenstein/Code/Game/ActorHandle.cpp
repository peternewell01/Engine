#include "Game/ActorHandle.hpp"


bool ActorHandle::operator==(ActorHandle const& other) const
{
	return m_data == other.m_data;
}

bool ActorHandle::operator!=(ActorHandle const& other) const
{
	return m_data != other.m_data;
}

const ActorHandle ActorHandle::INVALID(0x0000ffffu, 0x0000ffffu);

ActorHandle::ActorHandle()
{
	m_data = (0x0000ffffu << 16) | (0x0000ffffu & MAX_ACTOR_INDEX);
}

ActorHandle::ActorHandle(unsigned int uid, unsigned int index)
{
	m_data = (uid << 16) | (index & 0x0000ffffu);
}

bool ActorHandle::IsValid() const
{
	return m_data != ActorHandle::INVALID.m_data;
}

unsigned int ActorHandle::GetIndex() const
{
	return (m_data & MAX_ACTOR_INDEX);
}

bool ActorHandle::operator==(ActorHandle const& other)
{
	return m_data == other.m_data;
}

bool ActorHandle::operator!=(ActorHandle const& other)
{
	return m_data != other.m_data;
}
