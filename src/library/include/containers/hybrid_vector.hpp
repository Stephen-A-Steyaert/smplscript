/*

    smplscript, A Simple Scripting Language for Beginners
    Copyright (C) 2025  Stephen Steyaert

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.

*/

#pragma once

#include <algorithm>   // std::max
#include <cstddef>     // size_t
#include <stdexcept>   // exceptions
#include <cstdlib>     // malloc, free
#include <new>         // placement new
#include <type_traits> // std::is_trivially_destructible
#include <utility>     // std::move, std::forward

namespace containers
{
    /**
     * @brief A vector-like container that stores elements on the stack initially,
     *        and switches to heap allocation when capacity is exceeded.
     *
     * @tparam T Type of elements stored.
     * @tparam InitialCapacity Number of elements stored on stack before switching to heap.
     */
    template <typename T, size_t InitialCapacity>
    class HybridVector
    {
    public:
        /**
         * @brief Constructs an empty HybridVector.
         *
         * Initializes with stack storage and zero elements.
         */
        HybridVector()
            : mData(mStackData), mSize(0), mCapacity(InitialCapacity), mOnHeap(false) {}

        /**
         * @brief Constructs a HybridVector from an initializer list.
         *
         * If the list exceeds InitialCapacity, heap allocation is used automatically.
         *
         * @param init Initializer list of elements.
         */
        HybridVector(std::initializer_list<T> init)
            : mData(mStackData), mSize(0), mCapacity(InitialCapacity), mOnHeap(false)
        {
            reserve(init.size());
            for (const auto &val : init)
                emplace_back(val);
        }

        /**
         * @brief Constructs a HybridVector from a range of elements.
         *
         * Copies elements from [first, last) into the internal stack buffer if
         * there is enough space (up to InitialCapacity). Heap allocation is only used if the
         * range size exceeds InitialCapacity.
         *
         * @tparam InputIt Input iterator type.
         * @param first Iterator to the beginning of the range.
         * @param last Iterator to one past the end of the range.
         */
        template <typename InputIt>
        HybridVector(InputIt first, InputIt last)
            : mData(mStackData), mSize(0), mCapacity(InitialCapacity), mOnHeap(false)
        {
            size_t idx = 0;
            for (InputIt it = first; it != last; ++it)
            {
                if (idx < InitialCapacity) // strictly use stack buffer
                {
                    new (&mStackData[idx]) T(*it);
                    ++idx;
                }
                else
                {
                    // if range exceeds InitialCapacity, fallback to heap grow()
                    emplace_back(*it);
                }
            }
            mSize = idx;
        }

        /**
         * @brief Destructor, destroys elements and frees heap memory if used.
         */
        ~HybridVector()
        {
            if constexpr (!std::is_trivially_destructible_v<T>)
            {
                for (size_t i = 0; i < mSize; ++i)
                {
                    mData[i].~T();
                }
            }

            if (mOnHeap)
            {
                free(mData);
            }
        }

        HybridVector(const HybridVector &) = delete;            ///< Copy constructor disabled
        HybridVector &operator=(const HybridVector &) = delete; ///< Copy assignment disabled

        /**
         * @brief Move constructor.
         *
         * Moves data and state from another HybridVector.
         * If the data is on stack, performs element-wise move construction.
         *
         * @param other The other HybridVector to move from.
         */
        HybridVector(HybridVector &&other) noexcept
            : mData(other.mData), mSize(other.mSize), mCapacity(other.mCapacity), mOnHeap(other.mOnHeap)
        {
            if (!mOnHeap)
            {
                for (size_t i = 0; i < mSize; ++i)
                {
                    new (&mStackData[i]) T(std::move(other.mStackData[i]));
                    other.mStackData[i].~T();
                }
                mData = mStackData;
            }
            other.mData = nullptr;
            other.mSize = 0;
            other.mCapacity = 0;
            other.mOnHeap = false;
        }

        /**
         * @brief Move assignment operator.
         *
         * Frees existing heap data if any, then moves state and data from other.
         * If data is on stack, performs element-wise move construction.
         *
         * @param other The other HybridVector to move from.
         * @return Reference to *this.
         */
        HybridVector &operator=(HybridVector &&other) noexcept
        {
            if (this != &other)
            {
                if (mOnHeap)
                {
                    if constexpr (!std::is_trivially_destructible_v<T>)
                    {
                        for (size_t i = 0; i < mSize; ++i)
                            mData[i].~T();
                    }
                    free(mData);
                }

                mData = other.mData;
                mSize = other.mSize;
                mCapacity = other.mCapacity;
                mOnHeap = other.mOnHeap;

                if (!mOnHeap)
                {
                    for (size_t i = 0; i < mSize; ++i)
                    {
                        new (&mStackData[i]) T(std::move(other.mStackData[i]));
                        other.mStackData[i].~T();
                    }
                    mData = mStackData;
                }

                other.mData = nullptr;
                other.mSize = 0;
                other.mCapacity = 0;
                other.mOnHeap = false;
            }
            return *this;
        }

        /**
         * @brief Constructs a new element at the end of the vector by forwarding arguments.
         *
         * If capacity is exceeded, attempts to grow the internal buffer.
         *
         * @tparam Args Types of constructor arguments for T.
         * @param args Arguments forwarded to T's constructor.
         * @return true if the element was successfully constructed, false if allocation failed.
         */
        template <typename... Args>
        bool emplace_back(Args &&...args)
        {
            if (mSize == mCapacity)
            {
                if (!grow())
                    return false;
            }
            new (&mData[mSize]) T(std::forward<Args>(args)...);
            ++mSize;
            return true;
        }

        /**
         * @brief Reserve space for at least `newCapacity` elements.
         *
         * Grows heap buffer if `newCapacity > InitialCapacity`.
         * Shrinks back to stack storage if `newCapacity <= InitialCapacity`.
         *
         * @param newCapacity Desired capacity.
         * @return true if reservation succeeded, false if allocation failed.
         */
        bool reserve(size_t newCapacity)
        {
            if (newCapacity == mCapacity)
                return true;

            if (newCapacity <= InitialCapacity)
            {
                // Shrink back to stack if currently on heap
                if (mOnHeap)
                {
                    // Move elements to stack storage
                    for (size_t i = 0; i < mSize; ++i)
                    {
                        new (&mStackData[i]) T(std::move(mData[i]));
                    }

                    // Destroy old heap elements and free heap buffer
                    if constexpr (!std::is_trivially_destructible_v<T>)
                    {
                        for (size_t i = 0; i < mSize; ++i)
                            mData[i].~T();
                    }
                    free(mData);

                    mData = mStackData;
                    mCapacity = InitialCapacity;
                    mOnHeap = false;
                }
                else
                {
                    mCapacity = InitialCapacity; // Already on stack, just update capacity
                }
                return true;
            }

            // Allocate new heap buffer
            T *newData = static_cast<T *>(malloc(newCapacity * sizeof(T)));
            if (!newData)
                return false;

            for (size_t i = 0; i < mSize; ++i)
            {
                new (&newData[i]) T(std::move(mData[i]));
                if constexpr (!std::is_trivially_destructible_v<T>)
                    mData[i].~T();
            }

            if (mOnHeap)
                free(mData);

            mData = newData;
            mCapacity = newCapacity;
            mOnHeap = true;
            return true;
        }

        /**
         * @brief Access element by index with support for negative indexing.
         *
         * Negative indices count from the end (e.g. -1 is last element).
         *
         * @param index Index of element to access.
         * @return Reference to element.
         * @throws std::out_of_range If index is out of bounds.
         */
        T &operator[](int index)
        {
            if (index < 0)
                index = static_cast<int>(mSize) + index;
            if (index < 0 || static_cast<size_t>(index) >= mSize)
                throw std::out_of_range("HybridVector index out of range");
            return mData[static_cast<size_t>(index)];
        }

        /**
         * @brief Const overload of operator[].
         */
        const T &operator[](int index) const
        {
            if (index < 0)
                index = static_cast<int>(mSize) + index;
            if (index < 0 || static_cast<size_t>(index) >= mSize)
                throw std::out_of_range("HybridVector index out of range");
            return mData[static_cast<size_t>(index)];
        }

        /**
         * @brief Access element at given index with bounds checking and negative index support.
         *
         * @param index Index of element.
         * @return Reference to element.
         * @throws std::out_of_range If index is out of bounds.
         */
        T &at(int index)
        {
            if (index < 0)
                index = static_cast<int>(mSize) + index;
            if (index < 0 || static_cast<size_t>(index) >= mSize)
                throw std::out_of_range("HybridVector index out of range");
            return mData[static_cast<size_t>(index)];
        }

        /**
         * @brief Const overload of at().
         */
        const T &at(int index) const
        {
            if (index < 0)
                index = static_cast<int>(mSize) + index;
            if (index < 0 || static_cast<size_t>(index) >= mSize)
                throw std::out_of_range("HybridVector index out of range");
            return mData[static_cast<size_t>(index)];
        }

        /**
         * @brief Checks if the vector is empty.
         * @return true if empty, false otherwise.
         */
        bool empty() const
        {
            return mSize == 0;
        }

        /**
         * @brief Returns the current number of elements stored.
         * @return Current size.
         */
        size_t size() const { return mSize; }

        /**
         * @brief Returns the current capacity before needing to grow.
         * @return Current capacity.
         */
        size_t capacity() const { return mCapacity; }

        /**
         * @brief Returns pointer to first element.
         * @return Iterator to beginning.
         */
        T *begin() { return mData; }

        /**
         * @brief Returns pointer one past the last element.
         * @return Iterator to end.
         */
        T *end() { return mData + mSize; }

        /**
         * @brief Const iterator to first element.
         */
        const T *begin() const { return mData; }

        /**
         * @brief Const iterator one past last element.
         */
        const T *end() const { return mData + mSize; }

        /**
         * @brief Const iterator to first element.
         */
        const T *cbegin() const { return mData; }

        /**
         * @brief Const iterator one past last element.
         */
        const T *cend() const { return mData + mSize; }

    private:
        /**
         * @brief Attempts to grow the internal buffer by 25%.
         *
         * Allocates new heap storage and moves elements.
         *
         * @return true if successful, false if allocation failed or overflow.
         */
        bool grow()
        {
            size_t newCapacity = mCapacity + std::max<size_t>(1, mCapacity / 4);

            if (newCapacity <= mCapacity)
                return false;

            T *newData = static_cast<T *>(malloc(newCapacity * sizeof(T)));
            if (!newData)
                return false;

            for (size_t i = 0; i < mSize; ++i)
            {
                new (&newData[i]) T(std::move(mData[i]));
                if constexpr (!std::is_trivially_destructible_v<T>)
                    mData[i].~T();
            }

            if (mOnHeap)
                free(mData);

            mData = newData;
            mCapacity = newCapacity;
            mOnHeap = true;
            return true;
        }

    private:
        alignas(T) unsigned char mStackBuffer[sizeof(T) * InitialCapacity]; ///< Raw stack buffer.
        T *mStackData = reinterpret_cast<T *>(mStackBuffer);                ///< Stack view of buffer.
        T *mData;                                                           ///< Pointer to current buffer (stack or heap).
        size_t mSize;                                                       ///< Current number of elements.
        size_t mCapacity;                                                   ///< Current capacity of buffer.
        bool mOnHeap;                                                       ///< True if currently using heap allocation.
    };

} // namespace containers
