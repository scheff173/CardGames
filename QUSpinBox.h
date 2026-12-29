#ifndef Q_U_SPIN_BOX_H
#define Q_U_SPIN_BOX_H

// standard C++ header:
#include <limits>

// Qt header:
#include <QSpinBox>

// own header:
#include "Utils.h"

/** provides a class for a spin box widget which handles uint.
 *
 * This is inspired by
 * [QSpinBox with Unsigned Int for Hex Input](https://stackoverflow.com/a/26581445/7478597).
 */
class QUSpinBox: public QSpinBox {

  Q_OBJECT

  signals:
    void valueChanged(uint value);

  public:
    /// @name Construction & Destruction
    ///@{

    /** constructor.
     *
     * @param pQParent pointer to parent widget
     */
    explicit QUSpinBox(QWidget* pQParent = nullptr):
      QSpinBox(pQParent)
    {
      this->setRange(
        std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
      QObject::connect(this, QOverload<int>::of(&QSpinBox::valueChanged),
        [this](int value) { emit valueChanged((uint)value); });
    }

    /// destructor.
    virtual ~QUSpinBox() = default;

    /// no copy constructor.
    QUSpinBox(const QUSpinBox&) = delete;
    /// no copy assignment.
    QUSpinBox& operator=(const QUSpinBox&) = delete;

    ///@}
  public:
    /// @name Overloaded Access
    ///@{

    uint value() const { return (uint)QSpinBox::value(); }

    void setValue(uint value) { QSpinBox::setValue((int)value); }

    ///@}
  protected:
    /// @name Event Handlers
    ///@{

    virtual QString textFromValue(int value) const override
    {
      return QString::number((uint)value);
    }

    virtual int valueFromText(const QString& qText) const override
    {
      return (int)qText.toUInt();
    }

    ///@}
};

#endif // Q_U_SPIN_BOX_H
