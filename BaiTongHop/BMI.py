"""
BMI Calculator - Chương trình tính toán chỉ số BMI (Body Mass Index)

LUỒNG HOẠT ĐỘNG:
1. Khởi tạo đối tượng BMI_Calculator với cân nặng (kg) và chiều cao (m)
2. Gọi phương thức calculate_bmi() để tính chỉ số BMI = weight / (height^2)
3. Gọi phương thức categorize_body() để phân loại cơ thể dựa trên BMI:
   - BMI < 18.5: Thiếu cân
   - 18.5 <= BMI < 25: Bình thường
   - 25 <= BMI < 30: Thừa cân
   - BMI >= 30: Béo phì
4. Gọi phương thức display_result() để hiển thị kết quả đầy đủ
"""


class BMI_Calculator:
    """Lớp tính toán BMI (Body Mass Index) dựa trên cân nặng và chiều cao.
    
    Lớp này cung cấp các phương thức để tính toán chỉ số BMI, phân loại 
    tình trạng cơ thể và hiển thị kết quả một cách rõ ràng.
    
    Attributes:
        weight (float): Cân nặng của người dùng tính bằng kg.
        height (float): Chiều cao của người dùng tính bằng mét.
    """
    
    def __init__(self, weight, height):
        """Khởi tạo đối tượng BMI_Calculator với cân nặng và chiều cao.
        
        Constructor này lưu trữ thông tin cân nặng và chiều cao để sử dụng
        cho các phép tính BMI sau này.
        
        Args:
            weight (float): Cân nặng tính bằng kg. Phải là số dương.
            height (float): Chiều cao tính bằng mét. Phải là số dương.
        """
        # Lưu trữ cân nặng và chiều cao vào các thuộc tính của đối tượng
        self.weight = weight
        self.height = height
    
    def calculate_bmi(self):
        """Tính toán chỉ số BMI (Body Mass Index).
        
        Công thức BMI: BMI = weight / (height^2)
        Phương thức này thực hiện kiểm tra tính hợp lệ của dữ liệu đầu vào
        trước khi tính toán.
        
        Returns:
            float: Giá trị BMI đã được làm tròn đến 2 chữ số thập phân.
            
        Raises:
            ValueError: Nếu chiều cao <= 0 hoặc cân nặng < 0.
            
        Example:
            >>> calculator = BMI_Calculator(70, 1.75)
            >>> calculator.calculate_bmi()
            22.86
        """
        # Kiểm tra tính hợp lệ: chiều cao phải lớn hơn 0
        if self.height <= 0:
            raise ValueError("Chiều cao phải lớn hơn 0")
        
        # Kiểm tra tính hợp lệ: cân nặng không được âm
        if self.weight < 0:
            raise ValueError("Cân nặng không được âm")
        
        # Tính BMI theo công thức: BMI = cân nặng / (chiều cao ^ 2)
        bmi = self.weight / (self.height ** 2)
        
        # Làm tròn kết quả đến 2 chữ số thập phân và trả về
        return round(bmi, 2)
    
    def categorize_body(self):
        """Phân loại tình trạng cơ thể dựa trên chỉ số BMI.
        
        Phương thức này sử dụng các ngưỡng BMI tiêu chuẩn của WHO (Tổ chức Y tế Thế giới)
        để phân loại tình trạng cơ thể.
        
        Returns:
            str: Chuỗi mô tả phân loại cơ thể bằng tiếng Việt và tiếng Anh.
                Các giá trị có thể:
                - "Thiếu cân (Underweight)": BMI < 18.5
                - "Bình thường (Normal)": 18.5 <= BMI < 25
                - "Thừa cân (Overweight)": 25 <= BMI < 30
                - "Béo phì (Obese)": BMI >= 30
                
        Example:
            >>> calculator = BMI_Calculator(70, 1.75)
            >>> calculator.categorize_body()
            'Bình thường (Normal)'
        """
        # Tính chỉ số BMI bằng cách gọi phương thức calculate_bmi()
        bmi = self.calculate_bmi()
        
        # Phân loại dựa trên các ngưỡng BMI tiêu chuẩn
        if bmi < 18.5:
            # BMI dưới 18.5: Thiếu cân
            return "Thiếu cân (Underweight)"
        elif 18.5 <= bmi < 25:
            # BMI từ 18.5 đến dưới 25: Bình thường
            return "Bình thường (Normal)"
        elif 25 <= bmi < 30:
            # BMI từ 25 đến dưới 30: Thừa cân
            return "Thừa cân (Overweight)"
        else:
            # BMI từ 30 trở lên: Béo phì
            return "Béo phì (Obese)"
    
    def display_result(self):
        """Hiển thị kết quả BMI và phân loại cơ thể ra màn hình.
        
        Phương thức này in ra màn hình một bảng kết quả đẹp mắt bao gồm
        các thông tin: cân nặng, chiều cao, chỉ số BMI và phân loại.
        Nếu có lỗi xảy ra (ví dụ: dữ liệu không hợp lệ), sẽ hiển thị thông báo lỗi.
        
        Returns:
            None: Phương thức này không trả về giá trị, chỉ in ra màn hình.
            
        Example:
            >>> calculator = BMI_Calculator(70, 1.75)
            >>> calculator.display_result()
            ========================================
            KẾT QUẢ BMI
            ========================================
            Cân nặng: 70 kg
            Chiều cao: 1.75 m
            Chỉ số BMI: 22.86
            Phân loại: Bình thường (Normal)
            ========================================
        """
        try:
            # Tính chỉ số BMI
            bmi = self.calculate_bmi()
            
            # Phân loại tình trạng cơ thể
            category = self.categorize_body()
            
            # In tiêu đề với đường kẻ phân cách
            print("=" * 40)
            print("KẾT QUẢ BMI")
            print("=" * 40)
            
            # In thông tin chi tiết
            print(f"Cân nặng: {self.weight} kg")
            print(f"Chiều cao: {self.height} m")
            print(f"Chỉ số BMI: {bmi}")
            print(f"Phân loại: {category}")
            
            # In đường kẻ kết thúc
            print("=" * 40)
        except ValueError as e:
            # Xử lý lỗi nếu dữ liệu đầu vào không hợp lệ
            print(f"Lỗi: {e}")


# ============================================================================
# PHẦN CHƯƠNG TRÌNH CHÍNH - Menu CLI
# ============================================================================
def display_menu():
    """Hiển thị menu chính của chương trình."""
    print("\n" + "=" * 50)
    print("         CHƯƠNG TRÌNH TÍNH BMI")
    print("=" * 50)
    print("1. Nhập thông tin người")
    print("2. Tính BMI")
    print("3. Xem kết quả")
    print("4. Thoát")
    print("=" * 50)


def input_person_info():
    """Nhập thông tin người dùng từ bàn phím.
    
    Returns:
        tuple: (name, weight, height) hoặc None nếu người dùng hủy.
    """
    print("\n--- NHẬP THÔNG TIN NGƯỜI ---")
    try:
        name = input("Nhập tên: ").strip()
        if not name:
            print("Tên không được để trống!")
            return None
        
        weight = float(input("Nhập cân nặng (kg): "))
        if weight <= 0:
            print("Cân nặng phải lớn hơn 0!")
            return None
        
        height = float(input("Nhập chiều cao (m): "))
        if height <= 0:
            print("Chiều cao phải lớn hơn 0!")
            return None
        
        print(f"\n✓ Đã nhập thông tin: {name} - {weight}kg - {height}m")
        return (name, weight, height)
    except ValueError:
        print("Lỗi: Vui lòng nhập số hợp lệ!")
        return None


def calculate_bmi_for_person(person_info):
    """Tính BMI cho người đã nhập.
    
    Args:
        person_info (tuple): (name, weight, height)
    
    Returns:
        BMI_Calculator: Đối tượng BMI_Calculator đã được khởi tạo.
    """
    name, weight, height = person_info
    calculator = BMI_Calculator(weight=weight, height=height)
    return calculator


def view_result(person_info, calculator):
    """Hiển thị kết quả BMI với tên người.
    
    Args:
        person_info (tuple): (name, weight, height)
        calculator (BMI_Calculator): Đối tượng BMI_Calculator đã tính toán.
    """
    name, weight, height = person_info
    bmi = calculator.calculate_bmi()
    category = calculator.categorize_body()
    
    print("\n" + "=" * 50)
    print("              KẾT QUẢ BMI")
    print("=" * 50)
    print(f"Họ tên:      {name}")
    print(f"Cân nặng:    {weight} kg")
    print(f"Chiều cao:   {height} m")
    print(f"Chỉ số BMI:  {bmi}")
    print(f"Phân loại:   {category}")
    print("=" * 50)


def main():
    """Hàm main chứa vòng lặp menu CLI."""
    person_info = None  # Lưu thông tin người (name, weight, height)
    calculator = None   # Lưu đối tượng BMI_Calculator
    
    while True:
        display_menu()
        choice = input("\nChọn chức năng (1-4): ").strip()
        
        if choice == "1":
            # Nhập thông tin người
            person_info = input_person_info()
            calculator = None  # Reset calculator khi nhập thông tin mới
            
        elif choice == "2":
            # Tính BMI
            if person_info is None:
                print("\n⚠ Lỗi: Vui lòng nhập thông tin người trước (chọn 1)!")
            else:
                try:
                    calculator = calculate_bmi_for_person(person_info)
                    bmi = calculator.calculate_bmi()
                    print(f"\n✓ Đã tính BMI thành công: {bmi}")
                except ValueError as e:
                    print(f"\n✗ Lỗi khi tính BMI: {e}")
                    
        elif choice == "3":
            # Xem kết quả
            if person_info is None:
                print("\n⚠ Lỗi: Vui lòng nhập thông tin người trước (chọn 1)!")
            elif calculator is None:
                print("\n⚠ Lỗi: Vui lòng tính BMI trước (chọn 2)!")
            else:
                view_result(person_info, calculator)
                
        elif choice == "4":
            # Thoát
            print("\n✓ Cảm ơn bạn đã sử dụng chương trình!")
            print("  Chúc bạn sức khỏe tốt! 👋\n")
            break
            
        else:
            print("\n⚠ Lỗi: Vui lòng chọn số từ 1 đến 4!")
        
        # Dừng lại để người dùng đọc kết quả
        if choice in ["1", "2", "3"]:
            input("\nNhấn Enter để tiếp tục...")


if __name__ == "__main__":
    main()
