#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>
#include <climits>
using namespace cv;
using namespace std;

// Custom dynamic array implementation 
template<typename T>
class DynamicArray 
{
private:
    T* data;
    int size;
    int capacity;
    
public:
    DynamicArray() 
    {
        capacity = 10;
        size = 0;
        data = new T[capacity];
    }
    
    ~DynamicArray()
    {
        delete[] data;
    }
    
    void push_back(const T& val) 
    {
        if (size >= capacity) 
        {
            capacity *= 2;
            T* newData = new T[capacity];
            for (int i = 0; i < size; i++)
                newData[i] = data[i];
        
            delete[] data;
            data = newData;
        }
        data[size++] = val;
    }
    
    T& operator[](int k)
    {
        return data[k];
    }
    
    int getSize() const 
    {
        return size;
    }
    
    void clear() 
    {
        size = 0;
    }
};

double calculate_energy(Mat& img, int x, int y) 
{
    int height = img.rows;
    int width = img.cols;
    
    int left, right, up, down;

    if (x > 0) 
    left = x - 1;
    else 
    left = width - 1;
    

    if (x < width - 1)
    right = x + 1;
    else
    right = 0;

    if (y > 0) 
    up = y - 1;
    else 
    up = height - 1;
    
    if (y < height - 1) 
    down = y + 1;
    else
    down = 0;
    
    
    Vec3b left_pixel = img.at<Vec3b>(y, left);
    Vec3b right_pixel = img.at<Vec3b>(y, right);
    Vec3b up_pixel = img.at<Vec3b>(up, x);
    Vec3b down_pixel = img.at<Vec3b>(down, x);
    
    double deltaX_r = right_pixel[2] - left_pixel[2];
    double deltaX_g = right_pixel[1] - left_pixel[1];
    double deltaX_b = right_pixel[0] - left_pixel[0];
    
    double deltaY_r = down_pixel[2] - up_pixel[2];
    double deltaY_g = down_pixel[1] - up_pixel[1];
    double deltaY_b = down_pixel[0] - up_pixel[0];
    
    double gradX = deltaX_r * deltaX_r + deltaX_g * deltaX_g + deltaX_b * deltaX_b;
    double gradY = deltaY_r * deltaY_r + deltaY_g * deltaY_g + deltaY_b * deltaY_b;
    
    return sqrt(gradX + gradY);
}

DynamicArray<int> find_vertical_seam(Mat& img) 
{
    int height = img.rows;
    int width = img.cols;
    
    //Energy matrix
    double** energy = new double*[height];
    for (int i = 0; i < height; i++) 
    {
        energy[i] = new double[width];

        for (int j = 0; j < width; j++) 
        energy[i][j] = calculate_energy(img, j, i);
        
    }
    
    // minimum energy path matrix
    double** dp = new double*[height];
    int** parent = new int*[height];
    for (int i = 0; i < height; i++)
    {
        dp[i] = new double[width];
        parent[i] = new int[width];
    }
    
    for (int j = 0; j < width; j++)
    {
        dp[0][j] = energy[0][j];
        parent[0][j] = -1;
    }
    
    for (int i = 1; i < height; i++) 
    {
        for (int j = 0; j < width; j++) 
        {
            dp[i][j] = dp[i-1][j];
            parent[i][j] = j;
            
            if (j > 0 && dp[i-1][j-1] < dp[i][j]) 
            {
                dp[i][j] = dp[i-1][j-1];
                parent[i][j] = j-1;
            }
            
            if (j < width-1 && dp[i-1][j+1] < dp[i][j]) 
            {
                dp[i][j] = dp[i-1][j+1];
                parent[i][j] = j+1;
            }
            
            dp[i][j] += energy[i][j];
        }
    }
    
    // obtain min value
    int min_col = 0;
    for (int j = 1; j < width; j++) 
    {
        if (dp[height-1][j] < dp[height-1][min_col]) 
        min_col = j;
    }
    
    // Finding seam
    DynamicArray<int> seam;
    int col = min_col;
    for (int i = height - 1; i >= 0; i--) 
    {
        seam.push_back(col);
        if (i > 0) 
        col = parent[i][col];
    }
    
    // Reverse seam 
    for (int i = 0; i < seam.getSize() / 2; i++) 
    {
        int temp = seam[i];
        seam[i] = seam[seam.getSize() - 1 - i];
        seam[seam.getSize() - 1 - i] = temp;
    }
    
    for (int i = 0; i < height; i++) 
    {
        delete[] energy[i];
        delete[] dp[i];
        delete[] parent[i];
    }
    delete[] energy;
    delete[] dp;
    delete[] parent;
    
    return seam;
}

// Remove vertical seam 
Mat remove_vertical_seam(Mat& img, DynamicArray<int>& seam) 
{
    int height = img.rows;
    int width = img.cols;
    
    Mat new_img(height, width - 1, CV_8UC3);
    
    for (int i = 0; i < height; i++) 
    {
        int seam_col = seam[i];
        int new_col = 0;
        
        for (int j = 0; j < width; j++) 
        {
            if (j != seam_col) 
            {
                new_img.at<Vec3b>(i, new_col) = img.at<Vec3b>(i, j);
                new_col++;
            }
        }
    }
    
    return new_img;
}

// Horizontal seam
DynamicArray<int> find_horizontal_seam(Mat& img) 
{
    int height = img.rows;
    int width = img.cols;
    
    double** energy = new double*[height];
    for (int i = 0; i < height; i++) 
    {
        energy[i] = new double[width];
        for (int j = 0; j < width; j++) 
        energy[i][j] = calculate_energy(img, j, i);
    }
    
    double** dp = new double*[height];
    int** parent = new int*[height];
    for (int i = 0; i < height; i++) 
    {
        dp[i] = new double[width];
        parent[i] = new int[width];
    }
    
    // first column
    for (int i = 0; i < height; i++) 
    {
        dp[i][0] = energy[i][0];
        parent[i][0] = -1;
    }
    
    for (int j = 1; j < width; j++) 
    {
        for (int i = 0; i < height; i++) 
        {
            dp[i][j] = dp[i][j-1];
            parent[i][j] = i;
            
            if (i > 0 && dp[i-1][j-1] < dp[i][j]) 
            {
                dp[i][j] = dp[i-1][j-1];
                parent[i][j] = i-1;
            }
            
            if (i < height-1 && dp[i+1][j-1] < dp[i][j]) 
            {
                dp[i][j] = dp[i+1][j-1];
                parent[i][j] = i+1;
            }
            
            dp[i][j] += energy[i][j];
        }
    }
    
    //min value
    int min_row = 0;
    for (int i = 1; i < height; i++)
    {
        if (dp[i][width-1] < dp[min_row][width-1]) 
        min_row = i;
    }
    
    DynamicArray<int> seam;
    int row = min_row;
    for (int j = width - 1; j >= 0; j--) 
    {
        seam.push_back(row);
        if (j > 0) 
        row = parent[row][j];
        
    }
    
    // Reverse seam
    for (int i = 0; i < seam.getSize() / 2; i++) 
    {
        int temp = seam[i];
        seam[i] = seam[seam.getSize() - 1 - i];
        seam[seam.getSize() - 1 - i] = temp;
    }
    
    for (int i = 0; i < height; i++) 
    {
        delete[] energy[i];
        delete[] dp[i];
        delete[] parent[i];
    }

    delete[] energy;
    delete[] dp;
    delete[] parent;
    
    return seam;
}

// Remove horizontal seam
Mat remove_horizontal_seam(Mat& img, DynamicArray<int>& seam) 
{
    int height = img.rows;
    int width = img.cols;
    
    Mat new_img(height - 1, width, CV_8UC3);
    
    for (int j = 0; j < width; j++) 
    {
        int seamRow = seam[j];
        int newRow = 0;
        
        for (int i = 0; i < height; i++)
        {
            if (i != seamRow) 
            {
                new_img.at<Vec3b>(newRow, j) = img.at<Vec3b>(i, j);
                newRow++;
            }
        }
    }
    
    return new_img;
}

int main() 
{
    string input_path, output_path;
    int output_height, output_width;
    
    cout << "Enter input image path: ";
    cin >> input_path;
    cout << "Enter target height: ";
    cin >> output_height;
    cout << "Enter target width: ";
    cin >> output_width;
    cout << "Enter output image path: ";
    cin >> output_path;
    
    Mat img = imread(input_path);
    if (img.empty()) 
    {
        cout << "Couldn't read image: " << input_path << endl;
        return -1;
    }
    
    cout << "Original dimensions: " << img.rows << "x" << img.cols << endl;
    
    // Remove vertical seams
    while (img.cols > output_width) 
    {
        DynamicArray<int> vertical_seam = find_vertical_seam(img);
        img = remove_vertical_seam(img, vertical_seam);
    }
    
    // Remove horizontal seams
    while (img.rows > output_height) 
    {
        DynamicArray<int> horizontalSeam = find_horizontal_seam(img);
        img = remove_horizontal_seam(img, horizontalSeam);
    }
    
    cout << "Final dimensions: " << img.rows << "x" << img.cols << endl;
    
    if (!imwrite(output_path, img)) 
    {
        cout << "Could not save image" << output_path << endl;
        return -1;
    }
    
    cout << "Seam carving completed" << endl;
    
    return 0;
}